/*
 @licstart  The following is the entire license notice for the JavaScript code in this file.

 The MIT License (MIT)

 Copyright (C) 1997-2020 by Dimitri van Heesch

 Permission is hereby granted, free of charge, to any person obtaining a copy of this software
 and associated documentation files (the "Software"), to deal in the Software without restriction,
 including without limitation the rights to use, copy, modify, merge, publish, distribute,
 sublicense, and/or sell copies of the Software, and to permit persons to whom the Software is
 furnished to do so, subject to the following conditions:

 The above copyright notice and this permission notice shall be included in all copies or
 substantial portions of the Software.

 THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR IMPLIED, INCLUDING
 BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND
 NONINFRINGEMENT. IN NO EVENT SHALL THE AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM,
 DAMAGES OR OTHER LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
 OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE SOFTWARE.

 @licend  The above is the entire license notice for the JavaScript code in this file
*/
var NAVTREE =
[
  [ "ALMaSS Noctua pronuba MIDox", "index.html", [
    [ "MIDox implementation of the ALMaSS Noctua pronuba model", "index.html", "index" ],
    [ "Parameter keys", "noctua_parameters.html", null ],
    [ "Deviation register: Noctua rows", "noctua_deviations.html", [
      [ "NOC-01: Onset of winter, p. 21", "noctua_deviations.html#noc_01", null ],
      [ "NOC-02: MinT, p. 21", "noctua_deviations.html#noc_02", null ],
      [ "NOC-03: Table 3, p. 7 (Eq. 1, larvae)", "noctua_deviations.html#noc_03", null ],
      [ "NOC-04: Eq. 8, larval coefficients, p. 20", "noctua_deviations.html#noc_04", null ],
      [ "NOC-05: Eq. 7-8, larvae, pp. 19-20", "noctua_deviations.html#noc_05", null ],
      [ "NOC-06: Instar timing, p. 7; growth to pupation, p. 8", "noctua_deviations.html#noc_06", null ],
      [ "NOC-07: Vegetation removal, pp. 10, 21", "noctua_deviations.html#noc_07", null ],
      [ "NOC-08: Eq. 7-8, prepupae, pp. 19-20", "noctua_deviations.html#noc_08", null ],
      [ "NOC-09: Eq. 7-8, pupae, pp. 19-20", "noctua_deviations.html#noc_09", null ],
      [ "NOC-10: Soil cultivation, p. 21", "noctua_deviations.html#noc_10", null ],
      [ "NOC-11: Eq. 9, pp. 21-22", "noctua_deviations.html#noc_11", null ],
      [ "NOC-12: Representation, p. 3", "noctua_deviations.html#noc_12", null ],
      [ "NOC-13: Reproduction trigger, p. 12", "noctua_deviations.html#noc_13", null ],
      [ "NOC-14: Start of reproduction, p. 12", "noctua_deviations.html#noc_14", null ],
      [ "NOC-15: Adult lifespan and survival, pp. 12-13", "noctua_deviations.html#noc_15", null ],
      [ "NOC-16: Weather and activity, p. 16", "noctua_deviations.html#noc_16", null ],
      [ "NOC-17: Feeding and reserves, pp. 10-11", "noctua_deviations.html#noc_17", null ],
      [ "NOC-18: Nectar foraging, p. 11", "noctua_deviations.html#noc_18", null ],
      [ "NOC-19: Dispersal, p. 16", "noctua_deviations.html#noc_19", null ],
      [ "NOC-20: Egg batches, p. 14", "noctua_deviations.html#noc_20", null ],
      [ "NOC-21: Parasitoid, p. 17", "noctua_deviations.html#noc_21", null ],
      [ "NOC-22: Oviposition habitat, p. 14", "noctua_deviations.html#noc_22", null ],
      [ "NOC-23: Larval exposure, pp. 10, 18-19 (Eq. 4-6)", "noctua_deviations.html#noc_23", null ],
      [ "NOC-27: Egg and pupal exposure, burden between stages, p. 18", "noctua_deviations.html#noc_27", null ],
      [ "NOC-28: Pesticide body burden and response, pp. 18-19 (Eq. 4-6)", "noctua_deviations.html#noc_28", null ],
      [ "NOC-29: Adult exposure routes, pp. 18-19 (Eq. 4-6)", "noctua_deviations.html#noc_29", null ],
      [ "NOC-24: Egg thermal survival, p. 21 (Eq. 8)", "noctua_deviations.html#noc_24", null ],
      [ "NOC-25: Density-dependent mortality, p. 17 (Eq. 3)", "noctua_deviations.html#noc_25", null ],
      [ "NOC-26: Parasitoid founding, p. 17", "noctua_deviations.html#noc_26", null ],
      [ "NOC-30: Development, Eq. 1 with Tables 3-4, p. 7", "noctua_deviations.html#noc_30", null ],
      [ "NOC-31: Representation, p. 3; egg batches, p. 14", "noctua_deviations.html#noc_31", null ],
      [ "NOC-32: Representation, p. 3; larvae, pp. 10, 16-17", "noctua_deviations.html#noc_32", null ],
      [ "NOC-34: Parasitism, p. 17", "noctua_deviations.html#noc_34", null ],
      [ "NOC-35: Summer diapause, pp. 8, 12", "noctua_deviations.html#noc_35", null ],
      [ "NOC-36: Development, Eq. 1 with Tables 3-4, p. 7", "noctua_deviations.html#noc_36", null ],
      [ "NOC-37: Summer diapause, pp. 8, 12", "noctua_deviations.html#noc_37", null ],
      [ "NOC-38: Flight, p. 16; summer diapause, p. 8", "noctua_deviations.html#noc_38", null ],
      [ "NOC-39: Growth to pupation, p. 8; overwintering, p. 10", "noctua_deviations.html#noc_39", null ],
      [ "NOC-40: Flight, p. 16, and limitations (migration); summer diapause, p. 8", "noctua_deviations.html#noc_40", null ],
      [ "NOC-41: Larval development, Eq. 1, p. 3 (one temperature response for the species)", "noctua_deviations.html#noc_41", null ],
      [ "NOC-42: Adult emergence and flight start, pp. 8, 10, 16 (adults from June)", "noctua_deviations.html#noc_42", null ],
      [ "NOC-43: Density-dependent mortality, p. 17 (Eq. 3)", "noctua_deviations.html#noc_43", null ],
      [ "NOC-44: Density-dependent mortality, p. 17 (Eq. 3), and larval activity, p. 10", "noctua_deviations.html#noc_44", null ],
      [ "NOC-45: Density-dependent mortality, p. 17 (Eq. 3)", "noctua_deviations.html#noc_45", null ],
      [ "NOC-46: Stage transitions, pp. 7-8 (egg, larva and prepupa, pupa, adult)", "noctua_deviations.html#noc_46", null ],
      [ "NOC-33: Adult food supply (flower resources)", "noctua_deviations.html#noc_33", null ]
    ] ],
    [ "Namespaces", "namespaces.html", [
      [ "Namespace List", "namespaces.html", "namespaces_dup" ],
      [ "Namespace Members", "namespacemembers.html", [
        [ "All", "namespacemembers.html", null ],
        [ "Functions", "namespacemembers_func.html", null ],
        [ "Variables", "namespacemembers_vars.html", null ],
        [ "Enumerations", "namespacemembers_enum.html", null ]
      ] ]
    ] ],
    [ "Classes", "annotated.html", [
      [ "Class List", "annotated.html", "annotated_dup" ],
      [ "Class Index", "classes.html", null ],
      [ "Class Hierarchy", "hierarchy.html", "hierarchy" ],
      [ "Class Members", "functions.html", [
        [ "All", "functions.html", "functions_dup" ],
        [ "Functions", "functions_func.html", "functions_func" ],
        [ "Variables", "functions_vars.html", "functions_vars" ]
      ] ]
    ] ],
    [ "Files", "files.html", [
      [ "File List", "files.html", "files_dup" ],
      [ "File Members", "globals.html", [
        [ "All", "globals.html", null ],
        [ "Functions", "globals_func.html", null ],
        [ "Variables", "globals_vars.html", null ],
        [ "Enumerations", "globals_enum.html", null ]
      ] ]
    ] ]
  ] ]
];

var NAVTREEINDEX =
[
"ActivityEligibility_8cpp.html",
"classNoctua_1_1AdultSchedule.html#a0018cbf7d28865f9fc09260fa8d531f4",
"classNoctua__Population__Manager.html#a10f1c5b1b0a11f7398b748a84cc52897",
"classPollinator__Adult.html",
"namespaceActivityEligibility_1_1anonymous__namespace_02ActivityEligibility_8cpp_03.html#a2d764cc0a8f409f187073c9ac2a88d76",
"structNoctua_1_1AdultEnergy.html#af5392cc81634b82ebc7bb57b9c801cb2",
"structPollinator_1_1EnergyDayRecord.html#ac802625117a08c74a2e8692683873750"
];

const SYNCONMSG = 'click to disable panel synchronization';
const SYNCOFFMSG = 'click to enable panel synchronization';
const LISTOFALLMEMBERS = 'List of all members';