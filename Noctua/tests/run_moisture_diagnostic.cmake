# Explicit, potentially slow experiment. Not part of the default CTest suite.
foreach(required ALMASS_EXECUTABLE RUNTIME_INPUTS BINARY_DIRECTORY SOURCE_DIRECTORY)
  if(NOT DEFINED ${required})
    message(FATAL_ERROR "Missing ${required}")
  endif()
endforeach()
if(NOT DEFINED DIAGNOSTIC_DAYS)
  set(DIAGNOSTIC_DAYS 365)
endif()
if(NOT DIAGNOSTIC_DAYS MATCHES "^[0-9]+$" OR DIAGNOSTIC_DAYS LESS 1 OR DIAGNOSTIC_DAYS GREATER 365)
  message(FATAL_ERROR "DIAGNOSTIC_DAYS must be 1..365")
endif()
file(REAL_PATH "${RUNTIME_INPUTS}" runtime_root)
file(REAL_PATH "${BINARY_DIRECTORY}" binary_root)
cmake_path(IS_PREFIX runtime_root "${binary_root}" NORMALIZE inside_runtime)
if(inside_runtime OR NOT EXISTS "${RUNTIME_INPUTS}/DK/DK_ID300.lsb.gz")
  message(FATAL_ERROR "Require inputs and an output build directory outside the runtime repository")
endif()
string(TIMESTAMP run_id "%Y%m%dT%H%M%SZ" UTC)
set(run_directory "${binary_root}/noctua-moisture-diagnostic/${run_id}-${DIAGNOSTIC_DAYS}d")
if(EXISTS "${run_directory}")
  message(FATAL_ERROR "Refusing to overwrite existing experiment: ${run_directory}")
endif()
file(MAKE_DIRECTORY "${run_directory}")
message("Moisture experiment: ${run_directory}")
file(COPY "${RUNTIME_INPUTS}/DK" DESTINATION "${run_directory}")
foreach(input BatchALMaSS.ini GeneticFrequencies.txt tovALMaSSNectarPollenInput.txt
    crop_production_curves.csv crop_stacks.csv species_production_curves.csv)
  if(EXISTS "${RUNTIME_INPUTS}/${input}")
    file(COPY "${RUNTIME_INPUTS}/${input}" DESTINATION "${run_directory}")
  endif()
endforeach()
file(READ "${SOURCE_DIRECTORY}/Noctua/tests/moisture_diagnostic.cfg" config)
string(REPLACE "NOCTUA_MOISTURE_DIAGNOSTIC_DAYS (int) = 365"
  "NOCTUA_MOISTURE_DIAGNOSTIC_DAYS (int) = ${DIAGNOSTIC_DAYS}" config "${config}")
file(WRITE "${run_directory}/moisture_diagnostic.cfg" "${config}")
if(DEFINED SCREENING_SPECIFICATION)
  if(NOT EXISTS "${SCREENING_SPECIFICATION}")
    message(FATAL_ERROR "Screening requires an explicit existing JSON specification")
  endif()
  configure_file("${SCREENING_SPECIFICATION}" "${run_directory}/moisture-screening-specification.json" COPYONLY)
  file(APPEND "${run_directory}/moisture_diagnostic.cfg"
    "\nNOCTUA_MOISTURE_SCREENING_FILE (string) = \"moisture-screening-specification.json\"\n")
endif()
file(SHA256 "${ALMASS_EXECUTABLE}" executable_hash)
set(manifest "${run_directory}/manifest.txt")
file(WRITE "${manifest}" "Noctua moisture diagnostic v1\nUTC: ${run_id}\nDays: ${DIAGNOSTIC_DAYS}\n"
  "Executable SHA256: ${executable_hash}\nBuild: ${BUILD_INFO}\n"
  "OMP threads: 1; landscape workers: 4; seed: 42; no animal manager\n"
  "Scope: enabled Landscape exposure, not calibration or biological validation\n")
foreach(repo SOURCE_DIRECTORY RUNTIME_INPUTS)
  execute_process(COMMAND git -c "safe.directory=${${repo}}" -C "${${repo}}" rev-parse HEAD
    OUTPUT_VARIABLE revision OUTPUT_STRIP_TRAILING_WHITESPACE ERROR_QUIET)
  execute_process(COMMAND git -c "safe.directory=${${repo}}" -C "${${repo}}" status --short
    OUTPUT_VARIABLE status ERROR_QUIET)
  file(APPEND "${manifest}" "${repo}: ${${repo}}\nRevision: ${revision}\nStatus:\n${status}\n")
endforeach()
execute_process(COMMAND git -c "safe.directory=${SOURCE_DIRECTORY}" -C "${SOURCE_DIRECTORY}"
  diff --binary HEAD OUTPUT_FILE "${run_directory}/source-changes.patch" ERROR_QUIET)
file(GLOB_RECURSE inputs LIST_DIRECTORIES FALSE "${run_directory}/DK/*")
file(GLOB copied_inputs LIST_DIRECTORIES FALSE "${run_directory}/*.cfg" "${run_directory}/*.ini"
  "${run_directory}/*.txt" "${run_directory}/*.csv" "${run_directory}/*specification.json")
list(REMOVE_ITEM copied_inputs "${manifest}")
file(GLOB sources LIST_DIRECTORIES FALSE "${SOURCE_DIRECTORY}/Noctua/*.h" "${SOURCE_DIRECTORY}/Noctua/*.cpp"
  "${SOURCE_DIRECTORY}/Noctua/tests/*.cfg" "${SOURCE_DIRECTORY}/Noctua/tests/*.cmake"
  "${SOURCE_DIRECTORY}/Noctua/tests/*.json" "${SOURCE_DIRECTORY}/Noctua/tests/*.py")
list(APPEND sources "${SOURCE_DIRECTORY}/BatchALMaSS/ALMaSS_CmdLine.cpp" "${SOURCE_DIRECTORY}/CMakeLists.txt")
# Preserve contents as well as hashes, including sources not yet committed.
foreach(source IN LISTS sources)
  file(RELATIVE_PATH relative_source "${SOURCE_DIRECTORY}" "${source}")
  get_filename_component(relative_directory "${relative_source}" DIRECTORY)
  file(MAKE_DIRECTORY "${run_directory}/source-snapshot/${relative_directory}")
  file(COPY "${source}" DESTINATION "${run_directory}/source-snapshot/${relative_directory}")
endforeach()
list(APPEND inputs ${copied_inputs} ${sources})
list(SORT inputs)
foreach(input IN LISTS inputs)
  file(SHA256 "${input}" hash)
  file(APPEND "${manifest}" "SHA256 ${hash} ${input}\n")
endforeach()
execute_process(COMMAND "${CMAKE_COMMAND}" -E env "OMP_NUM_THREADS=1"
  "${ALMASS_EXECUTABLE}" moisture_diagnostic.cfg diagnostic-errors.txt --noctua-moisture-diagnostic
  WORKING_DIRECTORY "${run_directory}"
  OUTPUT_FILE "${run_directory}/stdout.txt" ERROR_FILE "${run_directory}/stderr.txt"
  RESULT_VARIABLE result TIMEOUT 7200)
file(APPEND "${manifest}" "Process result: ${result}\n")
file(READ "${run_directory}/stdout.txt" stdout)
foreach(output moisture-summary.json moisture-positions.json moisture-daily.jsonl
    moisture-screening-summary.json moisture-screening-histories.jsonl stdout.txt stderr.txt diagnostic-errors.txt)
  if(EXISTS "${run_directory}/${output}")
    file(SHA256 "${run_directory}/${output}" hash)
    file(APPEND "${manifest}" "OUTPUT_SHA256 ${hash} ${output}\n")
  endif()
endforeach()
# Legacy input failures can exit(0), so require the explicit completion marker.
if(NOT result STREQUAL "0" OR NOT stdout MATCHES "NOCTUA_MOISTURE_DIAGNOSTIC_COMPLETE")
  message(FATAL_ERROR "Moisture diagnostic incomplete (${result}); inspect ${run_directory}")
endif()
if(DEFINED SCREENING_SPECIFICATION AND (NOT EXISTS "${run_directory}/moisture-screening-summary.json"
    OR NOT EXISTS "${run_directory}/moisture-screening-histories.jsonl"))
  message(FATAL_ERROR "Missing requested screening outputs: ${run_directory}")
endif()
message("Moisture diagnostic complete: ${run_directory}/moisture-summary.json")
