#include "imgui.h"
#include "implot.h"
#include "../../imgui_poc/noctua_plot_style.h"
#include <iostream>
#include <stdexcept>

int main() {
    ImGui::CreateContext(); ImPlot::CreateContext();
    auto& io=ImGui::GetIO(); io.IniFilename=nullptr; io.DisplaySize=ImVec2(900,600); io.DeltaTime=1.0f/60;
    unsigned char* pixels; int width,height;
    io.Fonts->GetTexDataAsRGBA32(&pixels,&width,&height);
    int checks=0;
    try {
        // Reproduce a low first-year plateau with a much larger second-year peak.
        // Automatic fitting takes effect on the following frame.
        for(bool normalised:{false,true}) for(bool yearOne:{false,true}) {
            const double divisor=normalised ? 84.19 : 1.0;
            const double x[]={1,18,19,169,170,365,518,519,552,553,602};
            const double y[]={0,0,10/divisor,10/divisor,0,0,0,8419/divisor,8419/divisor,0,0};
            const double huge[]={1e6,1e6,1e6,1e6,1e6,1e6,1e6,1e6,1e6,1e6,1e6};
            const double peak=(yearOne ? 10 : 8419)/divisor;
            for(int frame=0;frame<3;++frame) {
                ImGui::NewFrame();
                ImGui::SetNextWindowSize(ImVec2(800,500));
                ImGui::Begin("Fit regression");
                ImPlot::PushStyleVar(ImPlotStyleVar_FitPadding,ImVec2(0,NoctuaPlotFitPadding));
                if(ImPlot::BeginPlot("Pupae",ImVec2(700,350))) {
                    ImPlot::SetupAxes("Day","Pupae",ImPlotAxisFlags_None,ImPlotAxisFlags_AutoFit|ImPlotAxisFlags_RangeFit);
                    ImPlot::SetupAxisLimits(ImAxis_X1,1,yearOne ? 365 : 602,ImPlotCond_Always);
                    ImPlot::HideNextItem(true,ImPlotCond_Always);
                    ImPlot::PlotLine("Hidden eggs",x,huge,11);
                    ImPlot::PlotLine("Pupae",x,y,11);
                    const auto limits=ImPlot::GetPlotLimits();
                    if(frame==2) {
                        ++checks;
                        if(!(limits.Y.Max>peak*1.05 && limits.Y.Max<peak*1.2 && limits.Y.Min<=0))
                            throw std::runtime_error("Peak must have headroom; hidden eggs must not set scale");
                    }
                    ImPlot::EndPlot();
                } else throw std::runtime_error("Plot was not rendered");
                ImPlot::PopStyleVar();
                ImGui::End(); ImGui::Render();
            }
        }
        std::cout<<checks<<" Noctua plot-fit cases passed\n";
    } catch(const std::exception& e) { std::cerr<<e.what()<<'\n'; return 1; }
    ImPlot::DestroyContext(); ImGui::DestroyContext(); return 0;
}
