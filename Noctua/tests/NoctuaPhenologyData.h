#pragma once
#include <array>
#include <cmath>
#include <istream>
#include <stdexcept>
#include <string>
#include <vector>
#include "../../lib/nlohmann/json.hpp"

// Read-only projection of the diagnostic output. No simulation rules live here.
struct NoctuaPhenologyData {
    std::vector<double> days, temperature;
    std::vector<double> pupation;
    std::vector<double> cap_removals;
    std::array<std::vector<double>,4> stages;
    std::array<std::vector<double>,8> instars;
    std::array<std::vector<double>,2> emergence;
    std::array<std::vector<double>,3> laying;

    static double Count(const nlohmann::json& value) {
        if (!value.is_number_integer() || value.get<double>() < 0)
            throw std::runtime_error("Invalid diagnostic count");
        return value.get<double>();
    }
    static NoctuaPhenologyData Read(std::istream& input, bool live = false) {
        NoctuaPhenologyData data;
        std::string line;
        while (std::getline(input,line)) {
            // The writer flushes complete lines. Never display a partial last row.
            if (live && input.eof()) break;
            const auto row = nlohmann::json::parse(line);
            if (Count(row.at("run_day")) != data.days.size())
                throw std::runtime_error("Non-consecutive diagnostic day");
            const auto& stages = row.at("stage_counts_egg_larva_pupa_female");
            const auto& instars = row.at("larval_instars_1_to_7_then_prepupa");
            if (!stages.is_array() || stages.size()!=4 || !instars.is_array() || instars.size()!=8)
                throw std::runtime_error("Unexpected diagnostic census shape");
            double larvae=0;
            for (unsigned i=0;i<8;++i) { const double n=Count(instars.at(i)); larvae+=n; data.instars[i].push_back(n); }
            for (unsigned i=0;i<4;++i) data.stages[i].push_back(Count(stages.at(i)));
            if (larvae!=data.stages[1].back()) throw std::runtime_error("Larval census does not balance");
            const double temp=row.at("temperature_c").get<double>();
            if (!std::isfinite(temp)) throw std::runtime_error("Invalid diagnostic temperature");
            data.temperature.push_back(temp);
            data.pupation.push_back(Count(row.at("pupation_events")));
            data.cap_removals.push_back(Count(row.value("diagnostic_female_cap_removals",nlohmann::json(0))));
            data.emergence[0].push_back(Count(row.at("female_emergences")));
            data.emergence[1].push_back(Count(row.at("omitted_male_emergences")));
            data.laying[0].push_back(Count(row.at("eggs_laid")));
            data.laying[1].push_back(Count(row.at("first_batch_eggs")));
            data.laying[2].push_back(Count(row.at("later_batch_eggs")));
            if (data.laying[0].back()!=data.laying[1].back()+data.laying[2].back())
                throw std::runtime_error("Laying totals do not balance");
            data.days.push_back(static_cast<double>(data.days.size()+1));
        }
        return data;
    }
};
