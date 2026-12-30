#include "NoctuaPhenologyData.h"
#include <sstream>
#include <iostream>
#include <fstream>
int main(int argc,char** argv) {
    using Json=nlohmann::json;
    int checks=0;
    auto require=[&](bool ok) { ++checks; if(!ok) throw std::runtime_error("Phenology reader assertion"); };
    try {
        Json row={{"run_day",0},{"temperature_c",5.0},
            {"stage_counts_egg_larva_pupa_female",{3,2,1,4}},
            {"larval_instars_1_to_7_then_prepupa",{0,0,1,1,0,0,0,0}},
            {"female_emergences",2},{"omitted_male_emergences",1},{"pupation_events",1},
            {"eggs_laid",3},{"first_batch_eggs",2},{"later_batch_eggs",1}};
        auto read=[](const std::string& text,bool live=false) { std::istringstream input(text); return NoctuaPhenologyData::Read(input,live); };
        const auto data=read(row.dump()+"\n");
        require(data.days.size()==1 && data.days[0]==1 && data.stages[1][0]==2);
        require(data.instars[2][0]==1 && data.emergence[0][0]==2 && data.laying[0][0]==3);
        require(read(row.dump()+"\n{\"run_day\":",true).days.size()==1);
        require(read(row.dump(),true).days.empty());
        require(read(row.dump()).days.size()==1);
        require(read("").days.empty());
        auto rejects=[&](Json bad) { bool rejected=false; try { read(bad.dump()+"\n"); } catch(const std::exception&) { rejected=true; } require(rejected); };
        auto bad=row; bad["run_day"]=1; rejects(bad);
        bad=row; bad["stage_counts_egg_larva_pupa_female"]={1,2}; rejects(bad);
        bad=row; bad["larval_instars_1_to_7_then_prepupa"][2]=2; rejects(bad);
        bad=row; bad["eggs_laid"]=4; rejects(bad);
        bad=row; bad["female_emergences"]=-1; rejects(bad);
        bad=row; bad["female_emergences"]=0.5; rejects(bad);
        bad=row; bad["diagnostic_female_cap_removals"]=-1; rejects(bad);
        auto capped=row; capped["diagnostic_female_cap_removals"]=3;
        require(read(capped.dump()+"\n").cap_removals[0]==3 && data.cap_removals[0]==0);
        bad=row; bad["temperature_c"]=nullptr; rejects(bad);
        auto second=row; second["run_day"]=1;
        require(read(row.dump()+"\n"+second.dump()+"\n",true).days.size()==2);
        for(int i=1;i<argc;++i) {
            std::ifstream input(argv[i]); require(static_cast<bool>(input));
            const auto actual=NoctuaPhenologyData::Read(input);
            require(!actual.days.empty());
            std::cout<<argv[i]<<": "<<actual.days.size()<<" days\n";
        }
        std::cout<<checks<<" phenology reader checks passed\n";
        return 0;
    } catch(const std::exception& error) { std::cerr<<error.what()<<'\n'; return 1; }
}
