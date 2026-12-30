#pragma once
#include "NoctuaPhenologyData.h"
#include <algorithm>
#include <numeric>

namespace Noctua {
// Assessment windows, not model parameters. See noctua_seasonal_targets.md.
// Dates are one-based days of a fixed 365-day year, inclusive at both ends.
inline nlohmann::json EventTiming(const std::vector<double>& counts,
    size_t begin, size_t end, int window_begin, int window_end)
{
    if (begin > end || end > counts.size()) throw std::invalid_argument("Invalid event range");
    double total=0, inside=0;
    int first=0, last=0;
    for (size_t i=begin;i<end;++i) {
        const double n=counts[i];
        if (!std::isfinite(n) || n<0) throw std::invalid_argument("Invalid event count");
        const int day=static_cast<int>(i-begin+1);
        total+=n;
        if (day>=window_begin && day<=window_end) inside+=n;
        if (n>0) { if (!first) first=day; last=day; }
    }
    nlohmann::json result={{"total",total},{"first_day",nullptr},{"p05_day",nullptr},
        {"median_day",nullptr},{"p95_day",nullptr},{"last_day",nullptr},
        {"fraction_in_working_window",nullptr}};
    if (!total) return result;
    result["first_day"]=first; result["last_day"]=last;
    result["fraction_in_working_window"]=inside/total;
    double cumulative=0;
    for(size_t i=begin;i<end;++i) {
        cumulative+=counts[i];
        const int day=static_cast<int>(i-begin+1);
        if(result["p05_day"].is_null() && cumulative>=0.05*total) result["p05_day"]=day;
        if(result["median_day"].is_null() && cumulative>=0.5*total) result["median_day"]=day;
        if(result["p95_day"].is_null() && cumulative>=0.95*total) result["p95_day"]=day;
    }
    return result;
}

inline nlohmann::json AssessSeasons(const NoctuaPhenologyData& data)
{
    const size_t n=data.days.size();
    auto shape=[n](const auto& series) { if(series.size()!=n) throw std::invalid_argument("Incomplete seasonal series"); };
    shape(data.pupation);
    shape(data.cap_removals);
    for(const auto& v:data.emergence) shape(v);
    for(const auto& v:data.laying) shape(v);
    for(const auto& v:data.instars) shape(v);
    std::vector<double> emergence(n);
    for(size_t i=0;i<n;++i) emergence[i]=data.emergence[0][i]+data.emergence[1][i];
    nlohmann::json years=nlohmann::json::array();
    for(size_t begin=0;begin<n;begin+=365) {
        const size_t end=(std::min)(begin+365,n);
        const bool complete=end-begin==365;
        auto adults=EventTiming(emergence,begin,end,152,212); // 1 June to 31 July
        auto eggs=EventTiming(data.laying[0],begin,end,213,273); // 1 August to 30 September
        auto pupae=EventTiming(data.pupation,begin,end,121,181); // descriptive May-June comparator
        nlohmann::json flags=nlohmann::json::array();
        if(!complete) flags.push_back("partial_year: timing quantiles describe observed events only");
        if(begin==0) flags.push_back("initialisation_year: inspect founder stages before interpretation");
        const double removed=std::accumulate(data.cap_removals.begin()+begin,data.cap_removals.begin()+end,0.0);
        if(removed>0) flags.push_back("diagnostic female thinning applied: not biological mortality or abundance calibration");
        const double winter_pupation=std::accumulate(data.pupation.begin()+begin,
            data.pupation.begin()+(std::min)(begin+59,end),0.0);
        if(winter_pupation>0) flags.push_back("January-February pupation: review prepupal release");
        if(complete) {
            if(adults["total"]==0) flags.push_back("no adult emergence observed");
            else if(adults["median_day"].get<int>()<152 || adults["median_day"].get<int>()>212)
                flags.push_back("median emergence outside provisional June-July window");
            if(eggs["total"]==0) flags.push_back("no egg laying observed");
            else if(eggs["fraction_in_working_window"].get<double>()<=0.5)
                flags.push_back("not a majority of eggs laid in August-September");
        }
        nlohmann::json winter=nullptr;
        if(complete) {
            winter=nlohmann::json::array();
            for(const auto& instar:data.instars) winter.push_back(instar[end-1]);
        }
        years.push_back({{"year",begin/365+1},{"complete_calendar_year",complete},
            {"recorded_days",end-begin},{"diagnostic_female_cap_removals",removed},{"adult_emergence_both_sexes",adults},
            {"female_emergence",EventTiming(data.emergence[0],begin,end,152,212)},
            {"eggs_laid",eggs},{"pupation",pupae},{"january_february_pupations",winter_pupation},
            {"december_31_instars_1_to_7_then_prepupa",winter},{"review_flags",flags}});
    }
    return {{"schema",1},{"date_convention","one-based day of a 365-day year; diagnostic starts 1 January"},
        {"purpose","Provisional seasonal assessment, not calibration acceptance or imposed model dates"},
        {"generation_count","not inferred from peaks; cohort ancestry is not recorded"},
        {"years",years}};
}
}
