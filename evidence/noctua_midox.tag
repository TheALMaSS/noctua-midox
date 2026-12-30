<?xml version='1.0' encoding='UTF-8' standalone='yes' ?>
<tagfile doxygen_version="1.18.0">
  <compound kind="file">
    <name>ActivityEligibility.cpp</name>
    <path>core/code/common/</path>
    <filename>ActivityEligibility_8cpp.html</filename>
    <includes id="ActivityEligibility_8h" name="ActivityEligibility.h" local="yes" import="no" module="no" objc="no">ActivityEligibility.h</includes>
    <namespace>ActivityEligibility</namespace>
    <namespace>ActivityEligibility::anonymous_namespace{ActivityEligibility.cpp}</namespace>
  </compound>
  <compound kind="file">
    <name>ActivityEligibility.h</name>
    <path>core/code/common/</path>
    <filename>ActivityEligibility_8h.html</filename>
    <class kind="struct">ActivityEligibility::HourlyWeather</class>
    <class kind="struct">ActivityEligibility::Thresholds</class>
    <class kind="struct">ActivityEligibility::Result</class>
    <namespace>ActivityEligibility</namespace>
  </compound>
  <compound kind="file">
    <name>DailyMortality.cpp</name>
    <path>core/code/common/</path>
    <filename>DailyMortality_8cpp.html</filename>
    <includes id="DailyMortality_8h" name="DailyMortality.h" local="yes" import="no" module="no" objc="no">DailyMortality.h</includes>
    <member kind="function">
      <type>double</type>
      <name>BoundedDailyMortalityProbability</name>
      <anchorfile>DailyMortality_8cpp.html</anchorfile>
      <anchor>a2c60bbb28c0feaed8607b3ee3eaa7d63</anchor>
      <arglist>(const double configured_probability)</arglist>
    </member>
    <member kind="function">
      <type>bool</type>
      <name>DailyMortalityOccurs</name>
      <anchorfile>DailyMortality_8cpp.html</anchorfile>
      <anchor>a51a13bc7e60642fca0f78b562498e539</anchor>
      <arglist>(const double configured_probability, const double unit_uniform_draw)</arglist>
    </member>
  </compound>
  <compound kind="file">
    <name>DailyMortality.h</name>
    <path>core/code/common/</path>
    <filename>DailyMortality_8h.html</filename>
    <member kind="function">
      <type>double</type>
      <name>BoundedDailyMortalityProbability</name>
      <anchorfile>DailyMortality_8h.html</anchorfile>
      <anchor>a019675b8c1c7da5f86f283b5dce410fb</anchor>
      <arglist>(double configured_probability)</arglist>
    </member>
    <member kind="function">
      <type>bool</type>
      <name>DailyMortalityOccurs</name>
      <anchorfile>DailyMortality_8h.html</anchorfile>
      <anchor>a5dedf86a3eb2d25953928f7f0859a0ec</anchor>
      <arglist>(double configured_probability, double unit_uniform_draw)</arglist>
    </member>
  </compound>
  <compound kind="file">
    <name>ThermalPerformance.cpp</name>
    <path>core/code/common/</path>
    <filename>ThermalPerformance_8cpp.html</filename>
    <includes id="ThermalPerformance_8h" name="ThermalPerformance.h" local="yes" import="no" module="no" objc="no">ThermalPerformance.h</includes>
    <member kind="function">
      <type>double</type>
      <name>ThermalPerformance</name>
      <anchorfile>ThermalPerformance_8cpp.html</anchorfile>
      <anchor>a5209bf3ef899d4c0717f12699f1413b4</anchor>
      <arglist>(const double temperature, const ThermalPerformanceParameters &amp;parameters)</arglist>
    </member>
  </compound>
  <compound kind="file">
    <name>ThermalPerformance.h</name>
    <path>core/code/common/</path>
    <filename>ThermalPerformance_8h.html</filename>
    <class kind="struct">ThermalPerformanceParameters</class>
    <member kind="function">
      <type>double</type>
      <name>ThermalPerformance</name>
      <anchorfile>ThermalPerformance_8h.html</anchorfile>
      <anchor>ab23e9920704f2d2cfbfe884eb1ec587e</anchor>
      <arglist>(double temperature, const ThermalPerformanceParameters &amp;parameters)</arglist>
    </member>
  </compound>
  <compound kind="file">
    <name>mainpage.md</name>
    <path>docs/papers/noctua/doxygen/</path>
    <filename>mainpage_8md.html</filename>
  </compound>
  <compound kind="file">
    <name>noctua_deviations.md</name>
    <path>docs/papers/noctua/doxygen/pages/</path>
    <filename>noctua__deviations_8md.html</filename>
  </compound>
  <compound kind="file">
    <name>noctua_parameters.md</name>
    <path>docs/papers/noctua/doxygen/pages/</path>
    <filename>noctua__parameters_8md.html</filename>
  </compound>
  <compound kind="file">
    <name>Noctua.cpp</name>
    <path>Noctua/</path>
    <filename>Noctua_8cpp.html</filename>
    <includes id="Noctua_8h" name="Noctua.h" local="yes" import="no" module="no" objc="no">Noctua.h</includes>
    <includes id="ThermalPerformance_8h" name="ThermalPerformance.h" local="yes" import="no" module="no" objc="no">../core/code/common/ThermalPerformance.h</includes>
    <includes id="DailyMortality_8h" name="DailyMortality.h" local="yes" import="no" module="no" objc="no">../core/code/common/DailyMortality.h</includes>
    <includes id="Noctua__Population__Manager_8h" name="Noctua_Population_Manager.h" local="yes" import="no" module="no" objc="no">Noctua_Population_Manager.h</includes>
    <namespace>Noctua</namespace>
    <namespace>Noctua::anonymous_namespace{Noctua.cpp}</namespace>
    <namespace>Noctua::Reference</namespace>
    <namespace>anonymous_namespace{Noctua.cpp}</namespace>
    <member kind="function">
      <type>CfgFloat</type>
      <name>cfg_NoctuaEggBackgroundMortality</name>
      <anchorfile>Noctua_8cpp.html</anchorfile>
      <anchor>ae1b7c155316017e429fa7b68ab0b9a70</anchor>
      <arglist>(&quot;NOCTUA_EGG_BACKGROUND_MORTALITY&quot;, CFG_CUSTOM, 0.005, 0.0, 1.0)</arglist>
    </member>
    <member kind="function">
      <type>CfgFloat</type>
      <name>cfg_NoctuaLarvalBaselineMortality</name>
      <anchorfile>Noctua_8cpp.html</anchorfile>
      <anchor>af77d903097a705c8adbf383c0d53d1fa</anchor>
      <arglist>(&quot;NOCTUA_LARVAL_BASELINE_MORTALITY&quot;, CFG_CUSTOM, 0.001, 0.0, 1.0)</arglist>
    </member>
    <member kind="function">
      <type>CfgFloat</type>
      <name>cfg_NoctuaSoilStageBaselineMortality</name>
      <anchorfile>Noctua_8cpp.html</anchorfile>
      <anchor>ac7bccb3afee40d141b82e7518cf29bdb</anchor>
      <arglist>(&quot;NOCTUA_SOIL_STAGE_BASELINE_MORTALITY&quot;, CFG_CUSTOM, 0.00015, 0.0, 1.0)</arglist>
    </member>
    <member kind="function">
      <type>CfgFloat</type>
      <name>cfg_NoctuaLarvalDensityAlpha</name>
      <anchorfile>Noctua_8cpp.html</anchorfile>
      <anchor>a170f6f8a810b53b7e1903dd7052578ce</anchor>
      <arglist>(&quot;NOCTUA_LARVAL_DENSITY_ALPHA&quot;, CFG_CUSTOM, 1.28e-3, 0.0, 1000.0)</arglist>
    </member>
    <member kind="function">
      <type>CfgFloat</type>
      <name>cfg_NoctuaLarvalDensityBeta</name>
      <anchorfile>Noctua_8cpp.html</anchorfile>
      <anchor>a111e5c90ec8efa8bdbf271ee4156cc30</anchor>
      <arglist>(&quot;NOCTUA_LARVAL_DENSITY_BETA&quot;, CFG_CUSTOM, 1.5, 0.0, 100.0)</arglist>
    </member>
    <member kind="function">
      <type>CfgInt</type>
      <name>cfg_NoctuaLarvalDensityForm</name>
      <anchorfile>Noctua_8cpp.html</anchorfile>
      <anchor>a608bc2733f5efaa04dd31ce545018c05</anchor>
      <arglist>(&quot;NOCTUA_LARVAL_DENSITY_FORM&quot;, CFG_CUSTOM, 2, 0, 2)</arglist>
    </member>
    <member kind="function">
      <type>CfgBool</type>
      <name>cfg_NoctuaLarvalCrowdingSizeAsymmetric</name>
      <anchorfile>Noctua_8cpp.html</anchorfile>
      <anchor>a4f8bfe136d2b33189307d3e696f48594</anchor>
      <arglist>(&quot;NOCTUA_LARVAL_CROWDING_SIZE_ASYMMETRIC&quot;, CFG_CUSTOM, true)</arglist>
    </member>
    <member kind="function">
      <type>CfgFloat</type>
      <name>cfg_NoctuaLarvalColdUpperTemperature</name>
      <anchorfile>Noctua_8cpp.html</anchorfile>
      <anchor>acee97f976926e6c8761da9d39ac69027</anchor>
      <arglist>(&quot;NOCTUA_LARVAL_COLD_UPPER_C&quot;, CFG_CUSTOM, 10.0, -1000.0, 50.0)</arglist>
    </member>
    <member kind="function">
      <type>CfgFloat</type>
      <name>cfg_NoctuaLarvalColdDailyMortality</name>
      <anchorfile>Noctua_8cpp.html</anchorfile>
      <anchor>af2c0cff0ce3279fff52e5919446fe42b</anchor>
      <arglist>(&quot;NOCTUA_LARVAL_COLD_DAILY_MORTALITY&quot;, CFG_CUSTOM, 0.001, 0.0, 1.0)</arglist>
    </member>
    <member kind="function">
      <type>CfgFloat</type>
      <name>cfg_NoctuaPupalMortalityAboveZero</name>
      <anchorfile>Noctua_8cpp.html</anchorfile>
      <anchor>ae39e74d27040e9d81d8c6e1ae004691d</anchor>
      <arglist>(&quot;NOCTUA_PUPAL_MORTALITY_ABOVE_ZERO&quot;, CFG_CUSTOM, 0.005, 0.0, 1.0)</arglist>
    </member>
    <member kind="function">
      <type>CfgFloat</type>
      <name>cfg_NoctuaPupalMortalityZeroToMinusFive</name>
      <anchorfile>Noctua_8cpp.html</anchorfile>
      <anchor>acd5eb76f284558b770b5e79b33a839ca</anchor>
      <arglist>(&quot;NOCTUA_PUPAL_MORTALITY_0_TO_M5&quot;, CFG_CUSTOM, 0.01, 0.0, 1.0)</arglist>
    </member>
    <member kind="function">
      <type>CfgFloat</type>
      <name>cfg_NoctuaPupalMortalityMinusFiveToMinusTen</name>
      <anchorfile>Noctua_8cpp.html</anchorfile>
      <anchor>a0339b10654b247b1c80d22c05590f0f1</anchor>
      <arglist>(&quot;NOCTUA_PUPAL_MORTALITY_M5_TO_M10&quot;, CFG_CUSTOM, 0.02, 0.0, 1.0)</arglist>
    </member>
    <member kind="function">
      <type>CfgFloat</type>
      <name>cfg_NoctuaPupalMortalityBelowMinusTen</name>
      <anchorfile>Noctua_8cpp.html</anchorfile>
      <anchor>af3877ea57f005d90337a46d6283b6ac5</anchor>
      <arglist>(&quot;NOCTUA_PUPAL_MORTALITY_BELOW_M10&quot;, CFG_CUSTOM, 0.05, 0.0, 1.0)</arglist>
    </member>
    <member kind="function">
      <type>CfgBool</type>
      <name>cfg_NoctuaMoistureMortality</name>
      <anchorfile>Noctua_8cpp.html</anchorfile>
      <anchor>a3af49ba8499f0dad494de0de6838894f</anchor>
      <arglist>(&quot;NOCTUA_MOISTURE_MORTALITY&quot;, CFG_CUSTOM, true)</arglist>
    </member>
    <member kind="function">
      <type>CfgArray_Double</type>
      <name>cfg_NoctuaMoistureLarvae</name>
      <anchorfile>Noctua_8cpp.html</anchorfile>
      <anchor>a601d82abcdbd7814fc7abc7f63972793</anchor>
      <arglist>(&quot;NOCTUA_MOISTURE_LARVAE&quot;, CFG_CUSTOM, 4, std::vector&lt; double &gt;{0.01, 1.5, 0.02, 0.01})</arglist>
    </member>
    <member kind="function">
      <type>CfgArray_Double</type>
      <name>cfg_NoctuaMoisturePrepupae</name>
      <anchorfile>Noctua_8cpp.html</anchorfile>
      <anchor>af0b244f7eb679d0c8111c15dccfa4476</anchor>
      <arglist>(&quot;NOCTUA_MOISTURE_PREPUPAE&quot;, CFG_CUSTOM, 2, std::vector&lt; double &gt;{0.01, 0.01})</arglist>
    </member>
    <member kind="function">
      <type>CfgFloat</type>
      <name>cfg_NoctuaSoilStageWetEdge</name>
      <anchorfile>Noctua_8cpp.html</anchorfile>
      <anchor>acde9f02e6d3e8a04139dbc62d1f9638e</anchor>
      <arglist>(&quot;NOCTUA_SOIL_STAGE_WET_EDGE_MPA&quot;, CFG_CUSTOM, 0.001, 0.0, 10.0)</arglist>
    </member>
    <member kind="function">
      <type>CfgInt</type>
      <name>cfg_NoctuaMoistureWetMaxInstar</name>
      <anchorfile>Noctua_8cpp.html</anchorfile>
      <anchor>a5566550a80aad196a16135892acdbddb</anchor>
      <arglist>(&quot;NOCTUA_MOISTURE_WET_MAX_INSTAR&quot;, CFG_CUSTOM, 6, 0, 6)</arglist>
    </member>
    <member kind="function">
      <type>CfgArray_Double</type>
      <name>cfg_NoctuaMoisturePupae</name>
      <anchorfile>Noctua_8cpp.html</anchorfile>
      <anchor>aeca5cab7aa6b9a091eec228c811e5355</anchor>
      <arglist>(&quot;NOCTUA_MOISTURE_PUPAE&quot;, CFG_CUSTOM, 4, std::vector&lt; double &gt;{0.001, 1.5, 0.01, 0.01})</arglist>
    </member>
    <member kind="function">
      <type>CfgFloat</type>
      <name>cfg_NoctuaSoilSuctionScale</name>
      <anchorfile>Noctua_8cpp.html</anchorfile>
      <anchor>a57d1f53efca3cd5a4d68bd8348472cf9</anchor>
      <arglist>(&quot;NOCTUA_SOIL_SUCTION_SCALE&quot;, CFG_CUSTOM, 1.0, 0.0001, 10000.0)</arglist>
    </member>
    <member kind="function">
      <type>CfgArray_Double</type>
      <name>cfg_NoctuaEggDevelopmentCurve</name>
      <anchorfile>Noctua_8cpp.html</anchorfile>
      <anchor>a5560b0e55c6c9fdfa367ee0ea85818d6</anchor>
      <arglist>(&quot;NOCTUA_EGG_DEVELOPMENT_LRF&quot;, CFG_CUSTOM, 4, std::vector&lt; double &gt;{0.2058359980583191, 0.0, 25.986513137817383, 29.000123977661133})</arglist>
    </member>
    <member kind="function">
      <type>CfgArray_Double</type>
      <name>cfg_NoctuaLarvalDevelopmentCurve</name>
      <anchorfile>Noctua_8cpp.html</anchorfile>
      <anchor>af85e3cce72ca923f20bc62cfae12f9f3</anchor>
      <arglist>(&quot;NOCTUA_LARVAL_DEVELOPMENT_LRF&quot;, CFG_CUSTOM, 4, std::vector&lt; double &gt;{0.034741, -4.2427, 27.45, 27.500043})</arglist>
    </member>
    <member kind="function">
      <type>CfgArray_Double</type>
      <name>cfg_NoctuaPupalDevelopmentCurve</name>
      <anchorfile>Noctua_8cpp.html</anchorfile>
      <anchor>afbc142e771bd393e6a7ca5df8f043f70</anchor>
      <arglist>(&quot;NOCTUA_PUPAL_DEVELOPMENT_LRF&quot;, CFG_CUSTOM, 4, std::vector&lt; double &gt;{0.051141, -3.3223, 29.9625, 35.0})</arglist>
    </member>
    <member kind="function">
      <type>CfgFloat</type>
      <name>cfg_NoctuaEggDevelopmentCutoff</name>
      <anchorfile>Noctua_8cpp.html</anchorfile>
      <anchor>a23a57fb72ac42c277bd0570c0904c07f</anchor>
      <arglist>(&quot;NOCTUA_EGG_DEVELOPMENT_CUTOFF_C&quot;, CFG_CUSTOM, 6.0, -50.0, 50.0)</arglist>
    </member>
    <member kind="function">
      <type>CfgFloat</type>
      <name>cfg_NoctuaLarvalDevelopmentCutoff</name>
      <anchorfile>Noctua_8cpp.html</anchorfile>
      <anchor>a428d1d01856a769e18d577478beda0b7</anchor>
      <arglist>(&quot;NOCTUA_LARVAL_DEVELOPMENT_CUTOFF_C&quot;, CFG_CUSTOM, 6.0, -50.0, 50.0)</arglist>
    </member>
    <member kind="function">
      <type>CfgFloat</type>
      <name>cfg_NoctuaPupalDevelopmentCutoff</name>
      <anchorfile>Noctua_8cpp.html</anchorfile>
      <anchor>a7c620c8d23e33b4acc9a0636d9f31cc3</anchor>
      <arglist>(&quot;NOCTUA_PUPAL_DEVELOPMENT_CUTOFF_C&quot;, CFG_CUSTOM, 7.0, -50.0, 50.0)</arglist>
    </member>
    <member kind="function">
      <type>CfgArray_Double</type>
      <name>cfg_NoctuaEggThermalSurvival</name>
      <anchorfile>Noctua_8cpp.html</anchorfile>
      <anchor>afdcf1da1e73fdf661be120ee1f879bb3</anchor>
      <arglist>(&quot;NOCTUA_EGG_THERMAL_SURVIVAL&quot;, CFG_CUSTOM, 3, std::vector&lt; double &gt;{16.465, -4.0, 0.1213})</arglist>
    </member>
    <member kind="function">
      <type>CfgArray_Double</type>
      <name>cfg_NoctuaLarvalThermalSurvival</name>
      <anchorfile>Noctua_8cpp.html</anchorfile>
      <anchor>ace56d61fc34d094ac287b56162fa1a4a</anchor>
      <arglist>(&quot;NOCTUA_LARVAL_THERMAL_SURVIVAL&quot;, CFG_CUSTOM, 3, std::vector&lt; double &gt;{22.33, -4.0, 0.119})</arglist>
    </member>
    <member kind="function">
      <type>CfgInt</type>
      <name>cfg_NoctuaWinterOnsetDay</name>
      <anchorfile>Noctua_8cpp.html</anchorfile>
      <anchor>ab5b8bfc44aec3e7129b762ab22ee2ce1</anchor>
      <arglist>(&quot;NOCTUA_WINTER_ONSET_DAY&quot;, CFG_CUSTOM, 334, 0, 364)</arglist>
    </member>
    <member kind="function">
      <type>CfgArray_Double</type>
      <name>cfg_NoctuaPupalMortalityBandEdges</name>
      <anchorfile>Noctua_8cpp.html</anchorfile>
      <anchor>a048b93ceb0dd37e6fa5cdf78d7f70765</anchor>
      <arglist>(&quot;NOCTUA_PUPAL_MORTALITY_BAND_EDGES_C&quot;, CFG_CUSTOM, 3, std::vector&lt; double &gt;{0.0, -5.0, -10.0})</arglist>
    </member>
    <member kind="function">
      <type>CfgArray_Int</type>
      <name>cfg_NoctuaCultivationOperations</name>
      <anchorfile>Noctua_8cpp.html</anchorfile>
      <anchor>a92f604851a85e3dae975bdc5c6359fa2</anchor>
      <arglist>(&quot;NOCTUA_CULTIVATION_OPERATIONS&quot;, CFG_CUSTOM, 16, std::vector&lt; int &gt;{autumn_plough, stubble_plough, winter_plough, deep_ploughing, spring_plough, summer_plough, autumn_or_spring_plough, stubble_cultivator_heavy, heavy_cultivator_aggregate, preseeding_cultivator, preseeding_cultivator_sow, autumn_harrow, spring_harrow, summer_harrow, winter_harrow, stubble_harrowing})</arglist>
    </member>
    <member kind="function">
      <type>CfgArray_Int</type>
      <name>cfg_NoctuaHostElementTypes</name>
      <anchorfile>Noctua_8cpp.html</anchorfile>
      <anchor>ab7e877c09af7b7a4f9a975943ca26acb</anchor>
      <arglist>(&quot;NOCTUA_HOST_ELEMENT_TYPES&quot;, CFG_CUSTOM, 27, std::vector&lt; int &gt;{tole_Hedges, tole_WoodlandMargin, tole_ForestAisle, tole_Copse, tole_Marsh, tole_Heath, tole_NaturalGrassWet, tole_PermPastureTussockyWet, tole_RoadsideVerge, tole_FieldBoundary, tole_PermPastureLowYield, tole_PermPastureTussocky, tole_PermanentSetaside, tole_PermPasture, tole_NaturalGrassDry, tole_PitDisused, tole_YoungForest, tole_HedgeBank, tole_BeetleBank, tole_RoadsideSlope, tole_HeritageSite, tole_UnknownGrass, tole_Wasteland, tole_FarmYoungForest, tole_OFarmYoungForest, tole_OPermPasture, tole_OPermPastureLowYield})</arglist>
    </member>
    <member kind="function">
      <type>CfgInt</type>
      <name>cfg_NoctuaWaterCellSearchRadius</name>
      <anchorfile>Noctua_8cpp.html</anchorfile>
      <anchor>a630c77245ef6faf3e0648fdb428b1e1a</anchor>
      <arglist>(&quot;NOCTUA_WATER_CELL_SEARCH_RADIUS_M&quot;, CFG_CUSTOM, 50, 10, 1000)</arglist>
    </member>
    <member kind="function">
      <type>CfgFloat</type>
      <name>cfg_NoctuaFeedingDevelopmentFraction</name>
      <anchorfile>Noctua_8cpp.html</anchorfile>
      <anchor>a406b2f0f7f2d3d261ed2e240822fa4ae</anchor>
      <arglist>(&quot;NOCTUA_FEEDING_DEVELOPMENT_FRACTION&quot;, CFG_CUSTOM, 0.8, 0.01, 0.99)</arglist>
    </member>
    <member kind="function">
      <type>CfgFloat</type>
      <name>cfg_NoctuaPrepupalThreshold</name>
      <anchorfile>Noctua_8cpp.html</anchorfile>
      <anchor>ac683a1e98ef51f5093f4e84a05ae509d</anchor>
      <arglist>(&quot;NOCTUA_PREPUPAL_THRESHOLD_C&quot;, CFG_CUSTOM, 8.0, -50.0, 50.0)</arglist>
    </member>
    <member kind="function">
      <type>CfgFloat</type>
      <name>cfg_NoctuaPrepupalReleaseDayLength</name>
      <anchorfile>Noctua_8cpp.html</anchorfile>
      <anchor>ad462be13f99bdd7e625617c34ced2c29</anchor>
      <arglist>(&quot;NOCTUA_PREPUPAL_RELEASE_DAYLENGTH_H&quot;, CFG_CUSTOM, 14.0, 0.0, 24.0)</arglist>
    </member>
    <member kind="function">
      <type>CfgFloat</type>
      <name>cfg_NoctuaPrepupalReleaseSd</name>
      <anchorfile>Noctua_8cpp.html</anchorfile>
      <anchor>afc9e33d2e9c9958c6734ee5a4ec9de6c</anchor>
      <arglist>(&quot;NOCTUA_PREPUPAL_RELEASE_SD_H&quot;, CFG_CUSTOM, 1.0, 0.0, 2.0)</arglist>
    </member>
    <member kind="function">
      <type>CfgFloat</type>
      <name>cfg_NoctuaDevelopmentRateSd</name>
      <anchorfile>Noctua_8cpp.html</anchorfile>
      <anchor>a8eb23bea70c2726b170a314fb4a99641</anchor>
      <arglist>(&quot;NOCTUA_DEVELOPMENT_RATE_SD&quot;, CFG_CUSTOM, 0.05, 0.0, 0.3)</arglist>
    </member>
    <member kind="function">
      <type>CfgFloat</type>
      <name>cfg_NoctuaCultivationMortality</name>
      <anchorfile>Noctua_8cpp.html</anchorfile>
      <anchor>af7c7f253a25d6270bed45d93f4919fd1</anchor>
      <arglist>(&quot;NOCTUA_CULTIVATION_MORTALITY&quot;, CFG_CUSTOM, 0.99, 0.0, 1.0)</arglist>
    </member>
    <member kind="function">
      <type>CfgFloat</type>
      <name>cfg_NoctuaFemaleFraction</name>
      <anchorfile>Noctua_8cpp.html</anchorfile>
      <anchor>a9ffe2c51578f06b901bf031cfdf3746f</anchor>
      <arglist>(&quot;NOCTUA_FEMALE_FRACTION&quot;, CFG_CUSTOM, 0.5, 0.0, 1.0)</arglist>
    </member>
    <member kind="function">
      <type>CfgFloat</type>
      <name>cfg_NoctuaEggKillTemperature</name>
      <anchorfile>Noctua_8cpp.html</anchorfile>
      <anchor>a247715f5a003ab87849d1133c68d3f20</anchor>
      <arglist>(&quot;NOCTUA_EGG_KILL_TEMPERATURE_C&quot;, CFG_CUSTOM, -10.0, -100.0, 50.0)</arglist>
    </member>
    <member kind="function">
      <type>CfgFloat</type>
      <name>cfg_NoctuaLarvalVegetationRemovalMortality</name>
      <anchorfile>Noctua_8cpp.html</anchorfile>
      <anchor>a18e8490c2d153223ffde233bbf456753</anchor>
      <arglist>(&quot;NOCTUA_LARVAL_VEGETATION_REMOVAL_MORTALITY&quot;, CFG_CUSTOM, 0.3, 0.0, 1.0)</arglist>
    </member>
    <member kind="function">
      <type>CfgInt</type>
      <name>cfg_NoctuaLarvalCohortSplitInstar</name>
      <anchorfile>Noctua_8cpp.html</anchorfile>
      <anchor>a08e65f6004b1e1803ebaa149c041e857</anchor>
      <arglist>(&quot;NOCTUA_LARVAL_COHORT_SPLIT_INSTAR&quot;, CFG_CUSTOM, 7, 1, 7)</arglist>
    </member>
    <member kind="function">
      <type>CfgFloat</type>
      <name>cfg_NoctuaPupationParasitismMaximum</name>
      <anchorfile>Noctua_8cpp.html</anchorfile>
      <anchor>ac48a7a44d5011bf12473e2919a3263fb</anchor>
      <arglist>(&quot;NOCTUA_PUPATION_PARASITISM_MAX&quot;, CFG_CUSTOM, 0.15, 0.0, 1.0)</arglist>
    </member>
    <member kind="function">
      <type>CfgBool</type>
      <name>cfg_NoctuaLarvaThresholdBasedPesticideResponse</name>
      <anchorfile>Noctua_8cpp.html</anchorfile>
      <anchor>a3396fd84b32591db995e24325ebb7a8a</anchor>
      <arglist>(&quot;NOCTUA_LARVA_THRESHOLD_BASED_PESTICIDE_RESPONSE&quot;, CFG_CUSTOM, false)</arglist>
    </member>
    <member kind="function">
      <type>CfgFloat</type>
      <name>cfg_NoctuaLarvaPesticideProbability</name>
      <anchorfile>Noctua_8cpp.html</anchorfile>
      <anchor>a8fda2710e07a5c1dcad331898404101e</anchor>
      <arglist>(&quot;NOCTUA_PPP_LARVA_PROB&quot;, CFG_CUSTOM, 0.0)</arglist>
    </member>
    <member kind="function">
      <type>CfgFloat</type>
      <name>cfg_NoctuaLarvaPesticideThreshold</name>
      <anchorfile>Noctua_8cpp.html</anchorfile>
      <anchor>a855a8ac36d93bdd5322348cd6b6aeffc</anchor>
      <arglist>(&quot;NOCTUA_PPP_LARVA_THRESHOLD&quot;, CFG_CUSTOM, 10000.0)</arglist>
    </member>
    <member kind="function">
      <type>CfgFloat</type>
      <name>cfg_NoctuaLarvaPesticideContactBodySurface</name>
      <anchorfile>Noctua_8cpp.html</anchorfile>
      <anchor>aa7a810cc62d1a9616a073e1439811993</anchor>
      <arglist>(&quot;NOCTUA_PPP_LARVA_CONTACT_BODY_SURFACE&quot;, CFG_CUSTOM, 0.0)</arglist>
    </member>
    <member kind="function">
      <type>CfgFloat</type>
      <name>cfg_NoctuaLarvaPesticideOversprayBodySurface</name>
      <anchorfile>Noctua_8cpp.html</anchorfile>
      <anchor>a16bdb315a6bf3190f3a7da2c6715d88a</anchor>
      <arglist>(&quot;NOCTUA_PPP_LARVA_OVERSPRAY_BODY_SURFACE&quot;, CFG_CUSTOM, 0.0)</arglist>
    </member>
    <member kind="function">
      <type>CfgFloat</type>
      <name>cfg_NoctuaLarvalLeafIntake</name>
      <anchorfile>Noctua_8cpp.html</anchorfile>
      <anchor>abe306014280114b3435205f31d7d1f60</anchor>
      <arglist>(&quot;NOCTUA_PPP_LARVAL_LEAF_INTAKE&quot;, CFG_CUSTOM, 0.0)</arglist>
    </member>
    <member kind="function">
      <type>CfgBool</type>
      <name>cfg_NoctuaEggThresholdBasedPesticideResponse</name>
      <anchorfile>Noctua_8cpp.html</anchorfile>
      <anchor>abcc931be096f88f959fdbeaa7c027913</anchor>
      <arglist>(&quot;NOCTUA_EGG_THRESHOLD_BASED_PESTICIDE_RESPONSE&quot;, CFG_CUSTOM, false)</arglist>
    </member>
    <member kind="function">
      <type>CfgFloat</type>
      <name>cfg_NoctuaEggPesticideProbability</name>
      <anchorfile>Noctua_8cpp.html</anchorfile>
      <anchor>a9f7009335f5ffff6cd8b446a6c94e495</anchor>
      <arglist>(&quot;NOCTUA_PPP_EGG_PROB&quot;, CFG_CUSTOM, 0.0)</arglist>
    </member>
    <member kind="function">
      <type>CfgFloat</type>
      <name>cfg_NoctuaEggPesticideThreshold</name>
      <anchorfile>Noctua_8cpp.html</anchorfile>
      <anchor>a3f65b2ec958e3e5d2f759ae332abc4d6</anchor>
      <arglist>(&quot;NOCTUA_PPP_EGG_THRESHOLD&quot;, CFG_CUSTOM, 10000.0)</arglist>
    </member>
    <member kind="function">
      <type>CfgFloat</type>
      <name>cfg_NoctuaEggPesticideOversprayBodySurface</name>
      <anchorfile>Noctua_8cpp.html</anchorfile>
      <anchor>a725d48b7684cd13630f1b9e4dff83d47</anchor>
      <arglist>(&quot;NOCTUA_PPP_EGG_OVERSPRAY_BODY_SURFACE&quot;, CFG_CUSTOM, 0.0)</arglist>
    </member>
    <member kind="function">
      <type>CfgBool</type>
      <name>cfg_NoctuaPupaThresholdBasedPesticideResponse</name>
      <anchorfile>Noctua_8cpp.html</anchorfile>
      <anchor>a852eda68fe24393b852441ad8a48462e</anchor>
      <arglist>(&quot;NOCTUA_PUPA_THRESHOLD_BASED_PESTICIDE_RESPONSE&quot;, CFG_CUSTOM, false)</arglist>
    </member>
    <member kind="function">
      <type>CfgFloat</type>
      <name>cfg_NoctuaPupaPesticideProbability</name>
      <anchorfile>Noctua_8cpp.html</anchorfile>
      <anchor>a524350f5fb5019859502f63b262cdf1a</anchor>
      <arglist>(&quot;NOCTUA_PPP_PUPA_PROB&quot;, CFG_CUSTOM, 0.0)</arglist>
    </member>
    <member kind="function">
      <type>CfgFloat</type>
      <name>cfg_NoctuaPupaPesticideThreshold</name>
      <anchorfile>Noctua_8cpp.html</anchorfile>
      <anchor>a12c82970368f9d16d81115e5cfc6ddc5</anchor>
      <arglist>(&quot;NOCTUA_PPP_PUPA_THRESHOLD&quot;, CFG_CUSTOM, 10000.0)</arglist>
    </member>
    <member kind="function">
      <type>CfgFloat</type>
      <name>cfg_NoctuaAdultDailyMortality</name>
      <anchorfile>Noctua_8cpp.html</anchorfile>
      <anchor>aad616c066379153310683598c2229fe9</anchor>
      <arglist>(&quot;NOCTUA_ADULT_DAILY_MORTALITY&quot;, CFG_CUSTOM, 0.005, 0.0, 1.0)</arglist>
    </member>
    <member kind="function">
      <type>CfgFloat</type>
      <name>cfg_NoctuaPhotoperiodFallMean</name>
      <anchorfile>Noctua_8cpp.html</anchorfile>
      <anchor>a62bb366a729ab60ac6c238e9dc50d3a3</anchor>
      <arglist>(&quot;NOCTUA_PHOTOPERIOD_RELEASE_FALL_MEAN_H&quot;, CFG_CUSTOM, 1.5, 0.0, 24.0)</arglist>
    </member>
    <member kind="function">
      <type>CfgFloat</type>
      <name>cfg_NoctuaPhotoperiodFallSd</name>
      <anchorfile>Noctua_8cpp.html</anchorfile>
      <anchor>ab9f3b0f2d97d55f475428579c8852431</anchor>
      <arglist>(&quot;NOCTUA_PHOTOPERIOD_RELEASE_FALL_SD_H&quot;, CFG_CUSTOM, 0.5, 0.0, 12.0)</arglist>
    </member>
    <member kind="function">
      <type>CfgFloat</type>
      <name>cfg_NoctuaPhotoperiodFallMin</name>
      <anchorfile>Noctua_8cpp.html</anchorfile>
      <anchor>ae0f733073a93affdfc01ab43ef57ea9b</anchor>
      <arglist>(&quot;NOCTUA_PHOTOPERIOD_RELEASE_FALL_MIN_H&quot;, CFG_CUSTOM, 1.0, 0.0, 24.0)</arglist>
    </member>
    <member kind="function">
      <type>CfgFloat</type>
      <name>cfg_NoctuaPhotoperiodFallMax</name>
      <anchorfile>Noctua_8cpp.html</anchorfile>
      <anchor>ac01693f92beb2c4e7df2b1c945deea49</anchor>
      <arglist>(&quot;NOCTUA_PHOTOPERIOD_RELEASE_FALL_MAX_H&quot;, CFG_CUSTOM, 2.0, 0.0, 24.0)</arglist>
    </member>
    <member kind="function">
      <type>CfgFloat</type>
      <name>cfg_NoctuaAestivationTemperature</name>
      <anchorfile>Noctua_8cpp.html</anchorfile>
      <anchor>af7c4d8526951b8149a857efae85b7014</anchor>
      <arglist>(&quot;NOCTUA_AESTIVATION_TEMPERATURE_C&quot;, CFG_CUSTOM, 15.5, -50.0, 100.0)</arglist>
    </member>
    <member kind="function">
      <type>CfgFloat</type>
      <name>cfg_NoctuaAestivationTemperatureSd</name>
      <anchorfile>Noctua_8cpp.html</anchorfile>
      <anchor>a9fb46de71ad984d07d14f5d76148f824</anchor>
      <arglist>(&quot;NOCTUA_AESTIVATION_TEMPERATURE_SD_C&quot;, CFG_CUSTOM, 0.0, 0.0, 20.0)</arglist>
    </member>
    <member kind="function">
      <type>CfgInt</type>
      <name>cfg_NoctuaAestivationWindowDays</name>
      <anchorfile>Noctua_8cpp.html</anchorfile>
      <anchor>aa078f50bb1b3b89cac467f99cfe87aae</anchor>
      <arglist>(&quot;NOCTUA_AESTIVATION_WINDOW_DAYS&quot;, CFG_CUSTOM, 7, 1, 60)</arglist>
    </member>
    <member kind="function">
      <type>CfgFloat</type>
      <name>cfg_NoctuaAestivationRestingFactor</name>
      <anchorfile>Noctua_8cpp.html</anchorfile>
      <anchor>ad742c4c47dbbf2f33a7d2501bb50ac9c</anchor>
      <arglist>(&quot;NOCTUA_AESTIVATION_RESTING_FACTOR&quot;, CFG_CUSTOM, 0.2, 0.0, 1.0)</arglist>
    </member>
    <member kind="function">
      <type>CfgFloat</type>
      <name>cfg_NoctuaAestivationCostMaxTemperature</name>
      <anchorfile>Noctua_8cpp.html</anchorfile>
      <anchor>aaa674d8741425989e33568cd038e4c01</anchor>
      <arglist>(&quot;NOCTUA_AESTIVATION_COST_MAX_TEMPERATURE_C&quot;, CFG_CUSTOM, 17.0, -50.0, 100.0)</arglist>
    </member>
    <member kind="function">
      <type>CfgFloat</type>
      <name>cfg_NoctuaLifespanMin</name>
      <anchorfile>Noctua_8cpp.html</anchorfile>
      <anchor>a505b2dbd53a52d1a0359ac9dc2f28e23</anchor>
      <arglist>(&quot;NOCTUA_ADULT_LIFESPAN_MIN_DAYS&quot;, CFG_CUSTOM, 30.0, 1.0, 365.0)</arglist>
    </member>
    <member kind="function">
      <type>CfgFloat</type>
      <name>cfg_NoctuaLifespanMean</name>
      <anchorfile>Noctua_8cpp.html</anchorfile>
      <anchor>ab042725b4c583bc3d2fdc9d973da5790</anchor>
      <arglist>(&quot;NOCTUA_ADULT_LIFESPAN_MEAN_DAYS&quot;, CFG_CUSTOM, 40.0, 1.0, 365.0)</arglist>
    </member>
    <member kind="function">
      <type>CfgFloat</type>
      <name>cfg_NoctuaLifespanSd</name>
      <anchorfile>Noctua_8cpp.html</anchorfile>
      <anchor>ae45b50b97a449940708dba3d80e5fe25</anchor>
      <arglist>(&quot;NOCTUA_ADULT_LIFESPAN_SD_DAYS&quot;, CFG_CUSTOM, 5.0, 0.0, 365.0)</arglist>
    </member>
    <member kind="function">
      <type>CfgInt</type>
      <name>cfg_NoctuaMaturationDelay</name>
      <anchorfile>Noctua_8cpp.html</anchorfile>
      <anchor>aca14d5721b9faa2ec057cc17975a2e4a</anchor>
      <arglist>(&quot;NOCTUA_MATURATION_DELAY_DAYS&quot;, CFG_CUSTOM, 7, 1, 365)</arglist>
    </member>
    <member kind="function">
      <type>CfgInt</type>
      <name>cfg_NoctuaLayingWindow</name>
      <anchorfile>Noctua_8cpp.html</anchorfile>
      <anchor>a6b432582c0d6af26bdec15962cfaea1b</anchor>
      <arglist>(&quot;NOCTUA_LAYING_WINDOW_DAYS&quot;, CFG_CUSTOM, 10, 1, 365)</arglist>
    </member>
    <member kind="function">
      <type>CfgInt</type>
      <name>cfg_NoctuaLifetimeEggsMin</name>
      <anchorfile>Noctua_8cpp.html</anchorfile>
      <anchor>a630769831bb290fd11095646ca2db0d4</anchor>
      <arglist>(&quot;NOCTUA_LIFETIME_EGGS_MIN&quot;, CFG_CUSTOM, 75, 1, 10000)</arglist>
    </member>
    <member kind="function">
      <type>CfgInt</type>
      <name>cfg_NoctuaLifetimeEggsMax</name>
      <anchorfile>Noctua_8cpp.html</anchorfile>
      <anchor>a7682d5bcedc4f45ce0c9f20554fdc06f</anchor>
      <arglist>(&quot;NOCTUA_LIFETIME_EGGS_MAX&quot;, CFG_CUSTOM, 1680, 1, 10000)</arglist>
    </member>
    <member kind="function">
      <type>CfgArray_Double</type>
      <name>cfg_NoctuaLifetimeEggsBeta</name>
      <anchorfile>Noctua_8cpp.html</anchorfile>
      <anchor>a40c93228cec9e47e50466930401c3116</anchor>
      <arglist>(&quot;NOCTUA_LIFETIME_EGGS_BETA&quot;, CFG_CUSTOM, 2, std::vector&lt; double &gt;{15.55, 4.449})</arglist>
    </member>
    <member kind="function">
      <type>CfgInt</type>
      <name>cfg_NoctuaBatchEggsMin</name>
      <anchorfile>Noctua_8cpp.html</anchorfile>
      <anchor>a560263568cda4fab8fce7481ab1060ee</anchor>
      <arglist>(&quot;NOCTUA_BATCH_EGGS_MIN&quot;, CFG_CUSTOM, 75, 1, 1000)</arglist>
    </member>
    <member kind="function">
      <type>CfgInt</type>
      <name>cfg_NoctuaBatchEggsMax</name>
      <anchorfile>Noctua_8cpp.html</anchorfile>
      <anchor>ab1d6aad199231509adb0258818ad970c</anchor>
      <arglist>(&quot;NOCTUA_BATCH_EGGS_MAX&quot;, CFG_CUSTOM, 850, 1, 1000)</arglist>
    </member>
    <member kind="function">
      <type>CfgInt</type>
      <name>cfg_NoctuaSingleBatchBelowEggs</name>
      <anchorfile>Noctua_8cpp.html</anchorfile>
      <anchor>a0d8476c8e552699414e25cc7c2eadb5c</anchor>
      <arglist>(&quot;NOCTUA_SINGLE_BATCH_BELOW_EGGS&quot;, CFG_CUSTOM, 225, 1, 10000)</arglist>
    </member>
    <member kind="function">
      <type>CfgInt</type>
      <name>cfg_NoctuaBatchesMin</name>
      <anchorfile>Noctua_8cpp.html</anchorfile>
      <anchor>a6f0beefe74bce119fbbe33cdb7696ba2</anchor>
      <arglist>(&quot;NOCTUA_BATCHES_MIN&quot;, CFG_CUSTOM, 3, 1, 20)</arglist>
    </member>
    <member kind="function">
      <type>CfgInt</type>
      <name>cfg_NoctuaBatchesMax</name>
      <anchorfile>Noctua_8cpp.html</anchorfile>
      <anchor>adad56aae4e91ceea3eecf77e0274c510</anchor>
      <arglist>(&quot;NOCTUA_BATCHES_MAX&quot;, CFG_CUSTOM, 5, 1, 20)</arglist>
    </member>
    <member kind="function">
      <type>CfgFloat</type>
      <name>cfg_NoctuaMinFlightTemperature</name>
      <anchorfile>Noctua_8cpp.html</anchorfile>
      <anchor>acfc7348f20fac4e6cef1140573bf270f</anchor>
      <arglist>(&quot;NOCTUA_FLIGHT_MIN_TEMPERATURE_C&quot;, CFG_CUSTOM, 8.0, -50.0, 50.0)</arglist>
    </member>
    <member kind="function">
      <type>CfgFloat</type>
      <name>cfg_NoctuaRainSuppression</name>
      <anchorfile>Noctua_8cpp.html</anchorfile>
      <anchor>abe2d6d27b128057dcd23ab737ad548ac</anchor>
      <arglist>(&quot;NOCTUA_FLIGHT_MAX_RAIN_MM_PER_H&quot;, CFG_CUSTOM, 5.0, 0.0, 1000.0)</arglist>
    </member>
    <member kind="function">
      <type>CfgFloat</type>
      <name>cfg_NoctuaWindSuppression</name>
      <anchorfile>Noctua_8cpp.html</anchorfile>
      <anchor>ac71dcf2a8203f8ecc8d2f37dda223d15</anchor>
      <arglist>(&quot;NOCTUA_FLIGHT_MAX_WIND_M_PER_S&quot;, CFG_CUSTOM, 12.0, 0.0, 1000.0)</arglist>
    </member>
    <member kind="function">
      <type>CfgFloat</type>
      <name>cfg_NoctuaDispersalMinimum</name>
      <anchorfile>Noctua_8cpp.html</anchorfile>
      <anchor>a38c72c7a8bf9cd4b2bb98d85a8ae025d</anchor>
      <arglist>(&quot;NOCTUA_DISPERSAL_MIN_M&quot;, CFG_CUSTOM, 100.0, 0.0, 100000.0)</arglist>
    </member>
    <member kind="function">
      <type>CfgFloat</type>
      <name>cfg_NoctuaDispersalMaximum</name>
      <anchorfile>Noctua_8cpp.html</anchorfile>
      <anchor>a7a7abfcfa70bf3d33cf2085eb3c970b8</anchor>
      <arglist>(&quot;NOCTUA_DISPERSAL_MAX_M&quot;, CFG_CUSTOM, 11000.0, 0.0, 100000.0)</arglist>
    </member>
    <member kind="function">
      <type>CfgFloat</type>
      <name>cfg_NoctuaDispersalSigmaFraction</name>
      <anchorfile>Noctua_8cpp.html</anchorfile>
      <anchor>a415a180324d43821ca13d8639e2e2782</anchor>
      <arglist>(&quot;NOCTUA_DISPERSAL_SIGMA_FRACTION&quot;, CFG_CUSTOM, 1.0/3.0, 0.0001, 10.0)</arglist>
    </member>
    <member kind="function">
      <type>CfgFloat</type>
      <name>cfg_NoctuaNectarDailyMaximum</name>
      <anchorfile>Noctua_8cpp.html</anchorfile>
      <anchor>a0fe4a5ce2c2d5bc10a5b3210faacde33</anchor>
      <arglist>(&quot;NOCTUA_NECTAR_DAILY_MAX_MG&quot;, CFG_CUSTOM, 100.0, 0.0, 10000.0)</arglist>
    </member>
    <member kind="function">
      <type>CfgFloat</type>
      <name>cfg_NoctuaAdultMass</name>
      <anchorfile>Noctua_8cpp.html</anchorfile>
      <anchor>a17e2eb4fe7494ca496330271b57f8521</anchor>
      <arglist>(&quot;NOCTUA_ADULT_MASS_MG&quot;, CFG_CUSTOM, 476.0, 1.0, 10000.0)</arglist>
    </member>
    <member kind="function">
      <type>CfgFloat</type>
      <name>cfg_NoctuaFlightPower</name>
      <anchorfile>Noctua_8cpp.html</anchorfile>
      <anchor>afc1c166160f485dcae9d2e35cd5b0414</anchor>
      <arglist>(&quot;NOCTUA_FLIGHT_POWER_W&quot;, CFG_CUSTOM, 0.123, 0.0, 10.0)</arglist>
    </member>
    <member kind="function">
      <type>CfgFloat</type>
      <name>cfg_NoctuaFlightSpeed</name>
      <anchorfile>Noctua_8cpp.html</anchorfile>
      <anchor>acc547a0d7eaa418c686670c7b0fa1c8d</anchor>
      <arglist>(&quot;NOCTUA_FLIGHT_SPEED_M_PER_S&quot;, CFG_CUSTOM, 4.0, 0.01, 100.0)</arglist>
    </member>
    <member kind="function">
      <type>CfgFloat</type>
      <name>cfg_NoctuaRestingPower</name>
      <anchorfile>Noctua_8cpp.html</anchorfile>
      <anchor>afa00c55f1c79f2d44c30a8660a86bfc3</anchor>
      <arglist>(&quot;NOCTUA_RESTING_POWER_W_AT_23C&quot;, CFG_CUSTOM, 0.00126, 0.0, 1.0)</arglist>
    </member>
    <member kind="function">
      <type>CfgFloat</type>
      <name>cfg_NoctuaRestingQ10</name>
      <anchorfile>Noctua_8cpp.html</anchorfile>
      <anchor>adfc7d81c2f19e11eb3fd1c7ff78dc9b8</anchor>
      <arglist>(&quot;NOCTUA_RESTING_Q10&quot;, CFG_CUSTOM, 2.8, 1.0, 10.0)</arglist>
    </member>
    <member kind="function">
      <type>CfgFloat</type>
      <name>cfg_NoctuaRestingReferenceTemperature</name>
      <anchorfile>Noctua_8cpp.html</anchorfile>
      <anchor>a8daedc5f3a00dc3d5179fce847b714c0</anchor>
      <arglist>(&quot;NOCTUA_RESTING_POWER_REFERENCE_C&quot;, CFG_CUSTOM, 23.0, -50.0, 60.0)</arglist>
    </member>
    <member kind="function">
      <type>CfgFloat</type>
      <name>cfg_NoctuaGutVolume</name>
      <anchorfile>Noctua_8cpp.html</anchorfile>
      <anchor>a59917a3b4a8bea75c5021a0649453d77</anchor>
      <arglist>(&quot;NOCTUA_GUT_VOLUME_UL&quot;, CFG_CUSTOM, 86.3, 0.001, 10000.0)</arglist>
    </member>
    <member kind="function">
      <type>CfgFloat</type>
      <name>cfg_NoctuaGutTurnover</name>
      <anchorfile>Noctua_8cpp.html</anchorfile>
      <anchor>a8343f8be67334f2ac9bfd250b91beea7</anchor>
      <arglist>(&quot;NOCTUA_GUT_TURNOVER_H&quot;, CFG_CUSTOM, 6.0, 0.01, 1000.0)</arglist>
    </member>
    <member kind="function">
      <type>CfgFloat</type>
      <name>cfg_NoctuaNectarDensity</name>
      <anchorfile>Noctua_8cpp.html</anchorfile>
      <anchor>a259f142e20fcadff77149b07802237f3</anchor>
      <arglist>(&quot;NOCTUA_NECTAR_DENSITY_MG_PER_UL&quot;, CFG_CUSTOM, 1.158, 0.01, 10.0)</arglist>
    </member>
    <member kind="function">
      <type>CfgFloat</type>
      <name>cfg_NoctuaNectarSugarFraction</name>
      <anchorfile>Noctua_8cpp.html</anchorfile>
      <anchor>a6203df7d57bf364d12cf1f7cb58c212b</anchor>
      <arglist>(&quot;NOCTUA_NECTAR_SUGAR_FRACTION&quot;, CFG_CUSTOM, 0.35, 0.000001, 1.0)</arglist>
    </member>
    <member kind="function">
      <type>CfgFloat</type>
      <name>cfg_NoctuaSugarEnergy</name>
      <anchorfile>Noctua_8cpp.html</anchorfile>
      <anchor>a0fd222d1c5bb7b0f23a71a41a4456dcc</anchor>
      <arglist>(&quot;NOCTUA_SUGAR_ENERGY_J_PER_MG&quot;, CFG_CUSTOM, 17.0, 0.0, 100.0)</arglist>
    </member>
    <member kind="function">
      <type>CfgFloat</type>
      <name>cfg_NoctuaShortTermPool</name>
      <anchorfile>Noctua_8cpp.html</anchorfile>
      <anchor>aa92963971d1b377513b38eaf73fbae6e</anchor>
      <arglist>(&quot;NOCTUA_SHORT_TERM_POOL_J&quot;, CFG_CUSTOM, 594.0, 0.0, 100000.0)</arglist>
    </member>
    <member kind="function">
      <type>CfgFloat</type>
      <name>cfg_NoctuaFatReserve</name>
      <anchorfile>Noctua_8cpp.html</anchorfile>
      <anchor>a577c5b8f0b3a61b6e7770f2bb4338c0a</anchor>
      <arglist>(&quot;NOCTUA_FAT_RESERVE_J&quot;, CFG_CUSTOM, 1000.0, 0.0, 100000.0)</arglist>
    </member>
    <member kind="function">
      <type>CfgFloat</type>
      <name>cfg_NoctuaReserveStorageEfficiency</name>
      <anchorfile>Noctua_8cpp.html</anchorfile>
      <anchor>a237eeefc371eb17f69a04abf8e71db47</anchor>
      <arglist>(&quot;NOCTUA_RESERVE_STORAGE_EFFICIENCY&quot;, CFG_CUSTOM, 1.0, 0.0, 1.0)</arglist>
    </member>
    <member kind="function">
      <type>CfgFloat</type>
      <name>cfg_NoctuaDeficitTolerance</name>
      <anchorfile>Noctua_8cpp.html</anchorfile>
      <anchor>af0e27a949f87d573944ca89fb73e278c</anchor>
      <arglist>(&quot;NOCTUA_ENERGY_DEFICIT_TOLERANCE_J&quot;, CFG_CUSTOM, 50.0, 0.0, 100000.0)</arglist>
    </member>
    <member kind="function">
      <type>CfgFloat</type>
      <name>cfg_NoctuaFeedingTimeFraction</name>
      <anchorfile>Noctua_8cpp.html</anchorfile>
      <anchor>afc4f71277d5947e07c9a9181a3fce97a</anchor>
      <arglist>(&quot;NOCTUA_FEEDING_TIME_FRACTION&quot;, CFG_CUSTOM, 0.25, 0.0, 1.0)</arglist>
    </member>
    <member kind="function">
      <type>CfgFloat</type>
      <name>cfg_NoctuaPerceptionRadius</name>
      <anchorfile>Noctua_8cpp.html</anchorfile>
      <anchor>a0d292034f66dddef0ebd78e41c213861</anchor>
      <arglist>(&quot;NOCTUA_PERCEPTION_RADIUS_M&quot;, CFG_CUSTOM, 500.0, 0.1, 100000.0)</arglist>
    </member>
    <member kind="function">
      <type>CfgFloat</type>
      <name>cfg_NoctuaPatchChoiceDistanceOffset</name>
      <anchorfile>Noctua_8cpp.html</anchorfile>
      <anchor>aebd8a3368c4a3e991b63ae59118ad784</anchor>
      <arglist>(&quot;NOCTUA_PATCH_CHOICE_DISTANCE_OFFSET&quot;, CFG_CUSTOM, 10.0, 0.0001, 1.0e6)</arglist>
    </member>
    <member kind="function">
      <type>CfgFloat</type>
      <name>cfg_NoctuaPatchChoiceDistanceExponent</name>
      <anchorfile>Noctua_8cpp.html</anchorfile>
      <anchor>a692fef890bdf0da0d2d503747d84809f</anchor>
      <arglist>(&quot;NOCTUA_PATCH_CHOICE_DISTANCE_EXPONENT&quot;, CFG_CUSTOM, 1.0, 0.0, 10.0)</arglist>
    </member>
    <member kind="function">
      <type>CfgFloat</type>
      <name>cfg_NoctuaFlowerCompetition</name>
      <anchorfile>Noctua_8cpp.html</anchorfile>
      <anchor>a8da8a4ec95b84e91d6629f06b4f21b2e</anchor>
      <arglist>(&quot;NOCTUA_FLOWER_COMPETITION&quot;, CFG_CUSTOM, 0.0, 0.0, 1.0)</arglist>
    </member>
    <member kind="function">
      <type>CfgFloat</type>
      <name>cfg_NoctuaPatchLeaveBaseProbability</name>
      <anchorfile>Noctua_8cpp.html</anchorfile>
      <anchor>ae596d5238c08b945282c901db58b6178</anchor>
      <arglist>(&quot;NOCTUA_PATCH_LEAVE_BASE_PROBABILITY&quot;, CFG_CUSTOM, 0.0, 0.0, 1.0)</arglist>
    </member>
    <member kind="function">
      <type>CfgFloat</type>
      <name>cfg_NoctuaPatchLeaveTimeCoefficient</name>
      <anchorfile>Noctua_8cpp.html</anchorfile>
      <anchor>ab2a245aebc8dd45a9847537766bcf9e3</anchor>
      <arglist>(&quot;NOCTUA_PATCH_LEAVE_TIME_COEFFICIENT&quot;, CFG_CUSTOM, 4.0, 0.0, 100.0)</arglist>
    </member>
    <member kind="function">
      <type>CfgFloat</type>
      <name>cfg_NoctuaPatchLeaveReferenceDensity</name>
      <anchorfile>Noctua_8cpp.html</anchorfile>
      <anchor>a50982fac3e7efb534b7bfcff2644bbc6</anchor>
      <arglist>(&quot;NOCTUA_PATCH_LEAVE_REFERENCE_DENSITY&quot;, CFG_CUSTOM, 4.0, 1.0e-6, 1.0e6)</arglist>
    </member>
    <member kind="function">
      <type>CfgFloat</type>
      <name>cfg_NoctuaLayingSiteFullArea</name>
      <anchorfile>Noctua_8cpp.html</anchorfile>
      <anchor>ab5ee1c9b20400a65c3ca2c2de3f6ce07</anchor>
      <arglist>(&quot;NOCTUA_LAYING_SITE_FULL_AREA_M2&quot;, CFG_CUSTOM, 10000.0, 1.0, 1.0e9)</arglist>
    </member>
    <member kind="function">
      <type>CfgFloat</type>
      <name>cfg_NoctuaPesticideProbability</name>
      <anchorfile>Noctua_8cpp.html</anchorfile>
      <anchor>ad00ed7cbb57798da7ec7b27216fb86a4</anchor>
      <arglist>(&quot;NOCTUA_PPP_PROB&quot;, CFG_CUSTOM, 0.0)</arglist>
    </member>
    <member kind="function">
      <type>CfgFloat</type>
      <name>cfg_NoctuaPesticideThreshold</name>
      <anchorfile>Noctua_8cpp.html</anchorfile>
      <anchor>a96f6958ea34803ec88af06dbe192a3d1</anchor>
      <arglist>(&quot;NOCTUA_PPP_THRESHOLD&quot;, CFG_CUSTOM, 10000.0)</arglist>
    </member>
    <member kind="function">
      <type>CfgFloat</type>
      <name>cfg_NoctuaPesticideDecayRate</name>
      <anchorfile>Noctua_8cpp.html</anchorfile>
      <anchor>a743e5f383729a324b3331f2ab436d137</anchor>
      <arglist>(&quot;NOCTUA_PPP_DECAY_RATE&quot;, CFG_CUSTOM, 0.0)</arglist>
    </member>
    <member kind="function">
      <type>CfgFloat</type>
      <name>cfg_NoctuaPesticideOversprayChance</name>
      <anchorfile>Noctua_8cpp.html</anchorfile>
      <anchor>a163e944661082f804fc1951920e3c474</anchor>
      <arglist>(&quot;NOCTUA_PPP_OVERSPRAY_CHANCE&quot;, CFG_CUSTOM, 0.5)</arglist>
    </member>
    <member kind="function">
      <type>CfgFloat</type>
      <name>cfg_NoctuaPesticideAbsorptionRateContact</name>
      <anchorfile>Noctua_8cpp.html</anchorfile>
      <anchor>a59754170e905c3744fc937a73af4c668</anchor>
      <arglist>(&quot;NOCTUA_PPP_ABSORPTION_RATE_Contact&quot;, CFG_CUSTOM, 0.1)</arglist>
    </member>
    <member kind="function">
      <type>CfgFloat</type>
      <name>cfg_NoctuaPesticideAbsorptionRateOverspray</name>
      <anchorfile>Noctua_8cpp.html</anchorfile>
      <anchor>ae53b066d3774ef5d2a7384a3dd9a8f11</anchor>
      <arglist>(&quot;NOCTUA_PPP_ABSORPTION_RATE_Overspray&quot;, CFG_CUSTOM, 0.1)</arglist>
    </member>
    <member kind="function">
      <type>CfgFloat</type>
      <name>cfg_NoctuaPesticideOversprayBodySurface</name>
      <anchorfile>Noctua_8cpp.html</anchorfile>
      <anchor>a59fcf034c2930d6337bbebc82e4334a6</anchor>
      <arglist>(&quot;NOCTUA_PPP_OVERSPRAY_BODY_SURFACE&quot;, CFG_CUSTOM, 0.0)</arglist>
    </member>
    <member kind="function">
      <type>CfgFloat</type>
      <name>cfg_NoctuaPesticideContactBodySurface</name>
      <anchorfile>Noctua_8cpp.html</anchorfile>
      <anchor>aaca86831efa570f2a298622b32a1ea2e</anchor>
      <arglist>(&quot;NOCTUA_PPP_CONTACT_BODY_SURFACE&quot;, CFG_CUSTOM, 0.0)</arglist>
    </member>
    <member kind="function">
      <type>CfgBool</type>
      <name>cfg_NoctuaAdultThresholdBasedPesticideResponse</name>
      <anchorfile>Noctua_8cpp.html</anchorfile>
      <anchor>adaa933d953b504b24a75d07d52eaaf7a</anchor>
      <arglist>(&quot;NOCTUA_ADULT_THRESHOLD_BASED_PESTICIDE_RESPONSE&quot;, CFG_CUSTOM, false)</arglist>
    </member>
    <member kind="function">
      <type>CfgBool</type>
      <name>cfg_NoctuaAdultDamageBasedPesticideResponse</name>
      <anchorfile>Noctua_8cpp.html</anchorfile>
      <anchor>a2099c7364c1fe8f1005a0fef362545ab</anchor>
      <arglist>(&quot;NOCTUA_ADULT_DAMAGE_BASED_PESTICIDE_RESPONSE&quot;, CFG_CUSTOM, false)</arglist>
    </member>
    <member kind="function">
      <type>CfgBool</type>
      <name>cfg_NoctuaAdultIntakeExposureOn</name>
      <anchorfile>Noctua_8cpp.html</anchorfile>
      <anchor>a709da4454e1df2684d09f73db51b19c9</anchor>
      <arglist>(&quot;NOCTUA_ADULT_INTAKE_EXPOSURE_ON&quot;, CFG_CUSTOM, true)</arglist>
    </member>
    <member kind="function">
      <type>CfgBool</type>
      <name>cfg_NoctuaAdultTopicalContactExposureOn</name>
      <anchorfile>Noctua_8cpp.html</anchorfile>
      <anchor>af4e85899aac3df177d72f59e4adfecd8</anchor>
      <arglist>(&quot;NOCTUA_ADULT_TOPICAL_CONTACT_EXPOSURE_ON&quot;, CFG_CUSTOM, true)</arglist>
    </member>
    <member kind="function">
      <type>CfgBool</type>
      <name>cfg_NoctuaAdultSurfaceContactExposureOn</name>
      <anchorfile>Noctua_8cpp.html</anchorfile>
      <anchor>ad4f80c29e215706ee0800172dcdefa68</anchor>
      <arglist>(&quot;NOCTUA_ADULT_SURFACE_CONTACT_EXPOSURE_ON&quot;, CFG_CUSTOM, true)</arglist>
    </member>
    <member kind="function">
      <type>CfgStr</type>
      <name>cfg_NoctuaTKTDECagsFile</name>
      <anchorfile>Noctua_8cpp.html</anchorfile>
      <anchor>a4d0255c28190956df86ec8a4d4a0fd2b</anchor>
      <arglist>(&quot;NOCTUA_TKTD_ECAGS_FILE&quot;, CFG_CUSTOM, &quot;CAGs/noctua_ecags_dk_20260728.json&quot;)</arglist>
    </member>
    <member kind="function">
      <type>CfgBool</type>
      <name>cfg_NoctuaTKTDParameterSamplesOn</name>
      <anchorfile>Noctua_8cpp.html</anchorfile>
      <anchor>abc6fd1242b961b81a923998532146391</anchor>
      <arglist>(&quot;NOCTUA_TKTD_PARAMETER_SAMPLES_ON&quot;, CFG_CUSTOM, false)</arglist>
    </member>
    <member kind="variable">
      <type>CfgFloat</type>
      <name>cfg_NoctuaPesticideAbsorptionRateContact</name>
      <anchorfile>Noctua_8cpp.html</anchorfile>
      <anchor>ab06dc7fcf2c62fe8c247c2a3a9396b71</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>CfgFloat</type>
      <name>cfg_NoctuaPesticideAbsorptionRateOverspray</name>
      <anchorfile>Noctua_8cpp.html</anchorfile>
      <anchor>ac94ca0211f1eb25d14565efefaaebd7b</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>CfgFloat</type>
      <name>cfg_NoctuaPesticideDecayRate</name>
      <anchorfile>Noctua_8cpp.html</anchorfile>
      <anchor>a9679c6e5588c078ff100946e13e43ccc</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>std::mt19937</type>
      <name>g_generator</name>
      <anchorfile>Noctua_8cpp.html</anchorfile>
      <anchor>aaf0680c63cacbd9e3a9572af20c3f443</anchor>
      <arglist></arglist>
    </member>
  </compound>
  <compound kind="file">
    <name>Noctua.h</name>
    <path>Noctua/</path>
    <filename>Noctua_8h.html</filename>
    <includes id="ThermalPerformance_8h" name="ThermalPerformance.h" local="yes" import="no" module="no" objc="no">../core/code/common/ThermalPerformance.h</includes>
    <class kind="struct">Noctua::LarvalDevelopmentState</class>
    <class kind="struct">Noctua::DensityMortalityParameters</class>
    <class kind="struct">Noctua::ThermalSurvivalParameters</class>
    <class kind="struct">Noctua::EggMortalityParameters</class>
    <class kind="struct">Noctua::LarvalColdMortalityParameters</class>
    <class kind="struct">Noctua::PupalMortalityParameters</class>
    <class kind="struct">Noctua::MoistureSurvivalParameters</class>
    <class kind="struct">Noctua::PrepupalMoistureStrengths</class>
    <class kind="struct">Noctua::ImmatureMoistureParameters</class>
    <class kind="struct">Noctua::LifetimeEggDistribution</class>
    <class kind="class">Noctua::AdultEggBudget</class>
    <class kind="struct">Noctua::AdultTimingParameters</class>
    <class kind="struct">Noctua::AdultTimingState</class>
    <class kind="struct">Noctua::AdultTimingDay</class>
    <class kind="struct">Noctua::AdultTimingOutcome</class>
    <class kind="class">Noctua::AdultTiming</class>
    <class kind="struct">Noctua::AdultScheduleParameters</class>
    <class kind="struct">Noctua::AdultScheduleDay</class>
    <class kind="struct">Noctua::ScheduledEggBatch</class>
    <class kind="struct">Noctua::AdultScheduleOutcome</class>
    <class kind="class">Noctua::AdultSchedule</class>
    <class kind="struct">Noctua::AdultEnergy</class>
    <class kind="struct">Noctua::PatchNectar</class>
    <class kind="struct">struct_Noctua</class>
    <class kind="class">Noctua_Base</class>
    <class kind="class">Noctua_EggBatch</class>
    <class kind="class">Noctua_Larva</class>
    <class kind="class">Noctua_Pupa</class>
    <class kind="class">Noctua_Female</class>
    <class kind="struct">Noctua_Female::LightCapture</class>
    <class kind="struct">Noctua_Female::Allocation</class>
    <namespace>Noctua</namespace>
    <namespace>Noctua::Reference</namespace>
    <member kind="enumeration">
      <type></type>
      <name>NoctuaState</name>
      <anchorfile>Noctua_8h.html</anchorfile>
      <anchor>a3b704c15d009ed8a821ba13d6b10096c</anchor>
      <arglist></arglist>
      <enumvalue file="Noctua_8h.html" anchor="a3b704c15d009ed8a821ba13d6b10096ca4f2a91e15af2631ff9424564b8a45fb2">Initial</enumvalue>
      <enumvalue file="Noctua_8h.html" anchor="a3b704c15d009ed8a821ba13d6b10096ca1bedc6fb14c15b2e99872ebdbc317bf2">Develop</enumvalue>
      <enumvalue file="Noctua_8h.html" anchor="a3b704c15d009ed8a821ba13d6b10096ca2b46dc67347bda7f95a4d24afc40771e">Dormant</enumvalue>
      <enumvalue file="Noctua_8h.html" anchor="a3b704c15d009ed8a821ba13d6b10096ca952f8d52fbca6da722e72d520acd6edd">Die</enumvalue>
      <enumvalue file="Noctua_8h.html" anchor="a3b704c15d009ed8a821ba13d6b10096ca1063e38cb53d94d386f21227fcd84717">Remove</enumvalue>
    </member>
  </compound>
  <compound kind="file">
    <name>Noctua_Population_Manager.cpp</name>
    <path>Noctua/</path>
    <filename>Noctua__Population__Manager_8cpp.html</filename>
    <includes id="Noctua__Population__Manager_8h" name="Noctua_Population_Manager.h" local="yes" import="no" module="no" objc="no">Noctua_Population_Manager.h</includes>
    <includes id="ActivityEligibility_8h" name="ActivityEligibility.h" local="yes" import="no" module="no" objc="no">../core/code/common/ActivityEligibility.h</includes>
    <namespace>Noctua</namespace>
    <namespace>Noctua::anonymous_namespace{Noctua_Population_Manager.cpp}</namespace>
    <member kind="function">
      <type>CfgInt</type>
      <name>cfg_NoctuaStartNumber</name>
      <anchorfile>Noctua__Population__Manager_8cpp.html</anchorfile>
      <anchor>a56d598b98cfda33c192814462cccbb5e</anchor>
      <arglist>(&quot;NOCTUA_START_NUMBER&quot;, CFG_CUSTOM, 0, 0, 10000000)</arglist>
    </member>
    <member kind="function">
      <type>CfgBool</type>
      <name>cfg_NoctuaPhenologyOutput</name>
      <anchorfile>Noctua__Population__Manager_8cpp.html</anchorfile>
      <anchor>a109497d01ac4d55ba6b442937ba5400f</anchor>
      <arglist>(&quot;NOCTUA_PHENOLOGY_OUTPUT&quot;, CFG_CUSTOM, false)</arglist>
    </member>
    <member kind="function">
      <type>CfgStr</type>
      <name>cfg_NoctuaPhenologyOutputFile</name>
      <anchorfile>Noctua__Population__Manager_8cpp.html</anchorfile>
      <anchor>a16dd816dec4aeb34d8498f6bc74c295a</anchor>
      <arglist>(&quot;NOCTUA_PHENOLOGY_OUTPUT_FILE&quot;, CFG_CUSTOM, &quot;NoctuaPhenology.csv&quot;)</arglist>
    </member>
    <member kind="variable">
      <type>CfgBool</type>
      <name>cfg_soil_water_potential_on</name>
      <anchorfile>Noctua__Population__Manager_8cpp.html</anchorfile>
      <anchor>adc9397c5302370441a63d6c27aa8facd</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>CfgInt</type>
      <name>cfg_landscape_version_year</name>
      <anchorfile>Noctua__Population__Manager_8cpp.html</anchorfile>
      <anchor>aef1a95b6a98671df4ca5f82299e04c9c</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>int</type>
      <name>g_thread_count</name>
      <anchorfile>Noctua__Population__Manager_8cpp.html</anchorfile>
      <anchor>a77e19e501e58cec4761b60fe160ffec9</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>std::mt19937</type>
      <name>g_generator</name>
      <anchorfile>Noctua__Population__Manager_8cpp.html</anchorfile>
      <anchor>aaf0680c63cacbd9e3a9572af20c3f443</anchor>
      <arglist></arglist>
    </member>
  </compound>
  <compound kind="file">
    <name>Noctua_Population_Manager.h</name>
    <path>Noctua/</path>
    <filename>Noctua__Population__Manager_8h.html</filename>
    <includes id="Noctua_8h" name="Noctua.h" local="yes" import="no" module="no" objc="no">Noctua.h</includes>
    <class kind="struct">Noctua::MoistureObservation</class>
    <class kind="struct">Noctua::MoistureExposure</class>
    <class kind="class">Noctua_Population_Manager</class>
    <class kind="struct">Noctua_Population_Manager::LayingSite</class>
    <class kind="struct">Noctua_Population_Manager::HostView</class>
    <class kind="struct">Noctua_Population_Manager::SurfaceCensusEntry</class>
    <class kind="struct">Noctua_Population_Manager::SurfaceCensusRecord</class>
    <namespace>Noctua</namespace>
    <member kind="enumeration">
      <type></type>
      <name>NoctuaLifeStage</name>
      <anchorfile>Noctua__Population__Manager_8h.html</anchorfile>
      <anchor>a7e7d05195f35c6cb0b030baa4e3dc1f0</anchor>
      <arglist></arglist>
      <enumvalue file="Noctua__Population__Manager_8h.html" anchor="a7e7d05195f35c6cb0b030baa4e3dc1f0af04ba3c635d301c987d90fc75c71775b">Egg</enumvalue>
      <enumvalue file="Noctua__Population__Manager_8h.html" anchor="a7e7d05195f35c6cb0b030baa4e3dc1f0a93f506c71e8bf703ff28eb79a366c444">Larva</enumvalue>
      <enumvalue file="Noctua__Population__Manager_8h.html" anchor="a7e7d05195f35c6cb0b030baa4e3dc1f0aa6c84b2e11a7a8c00cf7f2705914af0a">Pupa</enumvalue>
      <enumvalue file="Noctua__Population__Manager_8h.html" anchor="a7e7d05195f35c6cb0b030baa4e3dc1f0ab719ce180ec7bd9641fece2f920f4817">Female</enumvalue>
      <enumvalue file="Noctua__Population__Manager_8h.html" anchor="a7e7d05195f35c6cb0b030baa4e3dc1f0ae93f994f01c537c4e2f7d8528c3eb5e9">Count</enumvalue>
    </member>
  </compound>
  <compound kind="file">
    <name>Lepidoptera_Adult.cpp</name>
    <path>Pollinator/</path>
    <filename>Lepidoptera__Adult_8cpp.html</filename>
    <includes id="Lepidoptera__Adult_8h" name="Lepidoptera_Adult.h" local="yes" import="no" module="no" objc="no">Lepidoptera_Adult.h</includes>
  </compound>
  <compound kind="file">
    <name>Lepidoptera_Adult.h</name>
    <path>Pollinator/</path>
    <filename>Lepidoptera__Adult_8h.html</filename>
    <includes id="Pollinator__Adult_8h" name="Pollinator_Adult.h" local="yes" import="no" module="no" objc="no">Pollinator_Adult.h</includes>
    <class kind="class">Lepidoptera_Adult</class>
  </compound>
  <compound kind="file">
    <name>Pollinator_Adult.cpp</name>
    <path>Pollinator/</path>
    <filename>Pollinator__Adult_8cpp.html</filename>
    <includes id="Pollinator__Adult_8h" name="Pollinator_Adult.h" local="yes" import="no" module="no" objc="no">Pollinator_Adult.h</includes>
    <namespace>anonymous_namespace{Pollinator_Adult.cpp}</namespace>
    <namespace>Pollinator</namespace>
    <member kind="variable">
      <type>CfgBool</type>
      <name>l_pest_enable_pesticide_engine</name>
      <anchorfile>Pollinator__Adult_8cpp.html</anchorfile>
      <anchor>a8a5140a4350f7a88bfdccf7a71ab5f78</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>int</type>
      <name>g_pest_NoPPPs</name>
      <anchorfile>Pollinator__Adult_8cpp.html</anchorfile>
      <anchor>a13cbcb533644aee38253efb8d75d402d</anchor>
      <arglist></arglist>
    </member>
  </compound>
  <compound kind="file">
    <name>Pollinator_Adult.h</name>
    <path>Pollinator/</path>
    <filename>Pollinator__Adult_8h.html</filename>
    <includes id="ActivityEligibility_8h" name="ActivityEligibility.h" local="yes" import="no" module="no" objc="no">../core/code/common/ActivityEligibility.h</includes>
    <class kind="struct">Pollinator::PesticideParameters</class>
    <class kind="struct">Pollinator::EnergyParameters</class>
    <class kind="struct">Pollinator::GutContents</class>
    <class kind="struct">Pollinator::EnergyPools</class>
    <class kind="struct">Pollinator::SugarReceipt</class>
    <class kind="struct">Pollinator::EnergyCharge</class>
    <class kind="struct">Pollinator::EnergyDayRecord</class>
    <class kind="struct">Pollinator::PatchResidence</class>
    <class kind="struct">Pollinator::PatchLeavingParameters</class>
    <class kind="struct">Pollinator::EnergyDaySnapshot</class>
    <class kind="class">Pollinator_Adult</class>
    <namespace>Pollinator</namespace>
    <member kind="enumeration">
      <type></type>
      <name>TTypeOfPollinatorAdultState</name>
      <anchorfile>Pollinator__Adult_8h.html</anchorfile>
      <anchor>af3ce633a3184d1373d4a788f013e975e</anchor>
      <arglist></arglist>
      <enumvalue file="Pollinator__Adult_8h.html" anchor="af3ce633a3184d1373d4a788f013e975ea96fdddc24c5f90c1f2cc4da1c9cbc25f">toPAS_Initial</enumvalue>
      <enumvalue file="Pollinator__Adult_8h.html" anchor="af3ce633a3184d1373d4a788f013e975eab1720c96edcbb67189aca8775fcda7cf">toPAS_Overwinter</enumvalue>
      <enumvalue file="Pollinator__Adult_8h.html" anchor="af3ce633a3184d1373d4a788f013e975eaefa2ddb67519f6c224559afc23bc919e">toPAS_Develop</enumvalue>
      <enumvalue file="Pollinator__Adult_8h.html" anchor="af3ce633a3184d1373d4a788f013e975ea1aa3be2c2d9c6700699bfb218232ec65">toPAS_Forage</enumvalue>
      <enumvalue file="Pollinator__Adult_8h.html" anchor="af3ce633a3184d1373d4a788f013e975ea51af41d8e8a427a3b468419e259df4cc">toPAS_Lay</enumvalue>
      <enumvalue file="Pollinator__Adult_8h.html" anchor="af3ce633a3184d1373d4a788f013e975ea426caafed78a854fbd8c3705b8d343ea">toPAS_Reproduce</enumvalue>
      <enumvalue file="Pollinator__Adult_8h.html" anchor="af3ce633a3184d1373d4a788f013e975ea2125db726e13c59246671ec7c1427265">toPAS_Die</enumvalue>
    </member>
  </compound>
  <compound kind="file">
    <name>Pollinator_FlowerPatches.cpp</name>
    <path>Pollinator/</path>
    <filename>Pollinator__FlowerPatches_8cpp.html</filename>
    <includes id="Pollinator__FlowerPatches_8h" name="Pollinator_FlowerPatches.h" local="yes" import="no" module="no" objc="no">Pollinator_FlowerPatches.h</includes>
    <namespace>Pollinator</namespace>
    <namespace>Pollinator::anonymous_namespace{Pollinator_FlowerPatches.cpp}</namespace>
  </compound>
  <compound kind="file">
    <name>Pollinator_FlowerPatches.h</name>
    <path>Pollinator/</path>
    <filename>Pollinator__FlowerPatches_8h.html</filename>
    <class kind="struct">Pollinator::LocalFlowerResource</class>
    <class kind="struct">Pollinator::ElementAccessPoint</class>
    <class kind="struct">Pollinator::FoodPatch</class>
    <class kind="struct">Pollinator::FoodPatchCandidate</class>
    <class kind="class">Pollinator::FoodPatchCatalogue</class>
    <class kind="struct">Pollinator::StandingFlowerFood</class>
    <class kind="struct">Pollinator::TakenFlowerFood</class>
    <class kind="class">Pollinator::FlowerPatchSupply</class>
    <class kind="struct">Pollinator::FoodPatchSearchParameters</class>
    <class kind="struct">Pollinator::FoodPatchTarget</class>
    <namespace>Pollinator</namespace>
  </compound>
  <compound kind="file">
    <name>Pollinator_ImmaturePesticide.cpp</name>
    <path>Pollinator/</path>
    <filename>Pollinator__ImmaturePesticide_8cpp.html</filename>
    <includes id="Pollinator__ImmaturePesticide_8h" name="Pollinator_ImmaturePesticide.h" local="yes" import="no" module="no" objc="no">Pollinator_ImmaturePesticide.h</includes>
    <namespace>Pollinator</namespace>
    <member kind="variable">
      <type>CfgBool</type>
      <name>l_pest_enable_pesticide_engine</name>
      <anchorfile>Pollinator__ImmaturePesticide_8cpp.html</anchorfile>
      <anchor>a8a5140a4350f7a88bfdccf7a71ab5f78</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>int</type>
      <name>g_pest_NoPPPs</name>
      <anchorfile>Pollinator__ImmaturePesticide_8cpp.html</anchorfile>
      <anchor>a13cbcb533644aee38253efb8d75d402d</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>Landscape *</type>
      <name>g_landscape_ptr</name>
      <anchorfile>Pollinator__ImmaturePesticide_8cpp.html</anchorfile>
      <anchor>ab655d64f4a0ad4f2bf21caad0c6bd4ff</anchor>
      <arglist></arglist>
    </member>
  </compound>
  <compound kind="file">
    <name>Pollinator_ImmaturePesticide.h</name>
    <path>Pollinator/</path>
    <filename>Pollinator__ImmaturePesticide_8h.html</filename>
    <class kind="struct">Pollinator::ImmaturePesticideParameters</class>
    <class kind="class">Pollinator::ImmaturePesticideResponse</class>
    <namespace>Pollinator</namespace>
  </compound>
  <compound kind="file">
    <name>NoctuaParasitoidComposition.cpp</name>
    <path>PopulationCouplings/</path>
    <filename>NoctuaParasitoidComposition_8cpp.html</filename>
    <includes id="NoctuaParasitoidComposition_8h" name="NoctuaParasitoidComposition.h" local="yes" import="no" module="no" objc="no">NoctuaParasitoidComposition.h</includes>
    <includes id="Noctua__Population__Manager_8h" name="Noctua_Population_Manager.h" local="yes" import="no" module="no" objc="no">../Noctua/Noctua_Population_Manager.h</includes>
    <namespace>anonymous_namespace{NoctuaParasitoidComposition.cpp}</namespace>
    <namespace>PopulationCouplings</namespace>
    <namespace>PopulationCouplings::anonymous_namespace{NoctuaParasitoidComposition.cpp}</namespace>
  </compound>
  <compound kind="file">
    <name>NoctuaParasitoidComposition.h</name>
    <path>PopulationCouplings/</path>
    <filename>NoctuaParasitoidComposition_8h.html</filename>
    <class kind="class">PopulationCouplings::NoctuaHostAdapter</class>
    <class kind="class">PopulationCouplings::NoctuaParasitoidComposition</class>
    <namespace>PopulationCouplings</namespace>
  </compound>
  <compound kind="struct">
    <name>ActivityEligibility::HourlyWeather</name>
    <filename>structActivityEligibility_1_1HourlyWeather.html</filename>
    <member kind="variable">
      <type>double</type>
      <name>temperature_c</name>
      <anchorfile>structActivityEligibility_1_1HourlyWeather.html</anchorfile>
      <anchor>a760c9c49fd63864c9a9c5d6c861da9ee</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>double</type>
      <name>rainfall_mm_per_hour</name>
      <anchorfile>structActivityEligibility_1_1HourlyWeather.html</anchorfile>
      <anchor>ac875810315fc35df606ab47eb6ed63db</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>double</type>
      <name>wind_m_per_sec</name>
      <anchorfile>structActivityEligibility_1_1HourlyWeather.html</anchorfile>
      <anchor>a58d643301bef7b094a7a67ef94adc59d</anchor>
      <arglist></arglist>
    </member>
  </compound>
  <compound kind="struct">
    <name>ActivityEligibility::Result</name>
    <filename>structActivityEligibility_1_1Result.html</filename>
    <member kind="variable">
      <type>double</type>
      <name>eligible_hours</name>
      <anchorfile>structActivityEligibility_1_1Result.html</anchorfile>
      <anchor>a3219ae1492d774707a1d9a93ad46d8d8</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>double</type>
      <name>total_hours</name>
      <anchorfile>structActivityEligibility_1_1Result.html</anchorfile>
      <anchor>ab8a2b37b79f466e49da02190602d488d</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>double</type>
      <name>active_fraction</name>
      <anchorfile>structActivityEligibility_1_1Result.html</anchorfile>
      <anchor>ae16eab1c8b3fea522145441bcb902157</anchor>
      <arglist></arglist>
    </member>
  </compound>
  <compound kind="struct">
    <name>ActivityEligibility::Thresholds</name>
    <filename>structActivityEligibility_1_1Thresholds.html</filename>
    <member kind="variable">
      <type>double</type>
      <name>min_temperature_c</name>
      <anchorfile>structActivityEligibility_1_1Thresholds.html</anchorfile>
      <anchor>abe88c23666404e164ea13e711b63b5ba</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>double</type>
      <name>max_temperature_c</name>
      <anchorfile>structActivityEligibility_1_1Thresholds.html</anchorfile>
      <anchor>a488499e015e93ab5a01b185ad576d505</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>bool</type>
      <name>strict_temperature</name>
      <anchorfile>structActivityEligibility_1_1Thresholds.html</anchorfile>
      <anchor>a222a0f5e4416b4bc081096e175b30a4a</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>double</type>
      <name>max_rainfall_mm_per_hour</name>
      <anchorfile>structActivityEligibility_1_1Thresholds.html</anchorfile>
      <anchor>a01ec6dde3c23de03dd815a5e24bfdc52</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>double</type>
      <name>max_wind_m_per_sec</name>
      <anchorfile>structActivityEligibility_1_1Thresholds.html</anchorfile>
      <anchor>a98ca91f18950755f1b31ae8baf16d5a3</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>bool</type>
      <name>use_wind_gate</name>
      <anchorfile>structActivityEligibility_1_1Thresholds.html</anchorfile>
      <anchor>a3e5c6184d8cc53ef0b3047a5a08accec</anchor>
      <arglist></arglist>
    </member>
  </compound>
  <compound kind="class">
    <name>Lepidoptera_Adult</name>
    <filename>classLepidoptera__Adult.html</filename>
    <base>Pollinator_Adult</base>
    <member kind="function">
      <type></type>
      <name>Lepidoptera_Adult</name>
      <anchorfile>classLepidoptera__Adult.html</anchorfile>
      <anchor>ae0d774f27e2509118696b25cc6890018</anchor>
      <arglist>(int x, int y, Landscape *landscape, double mass_mg, double daily_nectar_sugar_limit_mg, TTypeOfPollinatorAdultState initial_state=TTypeOfPollinatorAdultState::toPAS_Initial)</arglist>
    </member>
    <member kind="function">
      <type>double</type>
      <name>NectarSugarConsumedToday</name>
      <anchorfile>classLepidoptera__Adult.html</anchorfile>
      <anchor>a32cc0ae1aa8aae3389288024a7813b40</anchor>
      <arglist>() const</arglist>
    </member>
    <member kind="function">
      <type>double</type>
      <name>RemainingNectarAllowance</name>
      <anchorfile>classLepidoptera__Adult.html</anchorfile>
      <anchor>a184001de786936389acc644fd8aa8bfe</anchor>
      <arglist>() const</arglist>
    </member>
    <member kind="function">
      <type>double</type>
      <name>ConsumeNectarSugar</name>
      <anchorfile>classLepidoptera__Adult.html</anchorfile>
      <anchor>aca527e6c5a8c74ec3b73e28c17e61817</anchor>
      <arglist>(double offered_mg)</arglist>
    </member>
    <member kind="function" protection="protected">
      <type>void</type>
      <name>ResetDailyNectar</name>
      <anchorfile>classLepidoptera__Adult.html</anchorfile>
      <anchor>ae1bfc52722f5579aaa1a9fe2f1fae9e2</anchor>
      <arglist>()</arglist>
    </member>
    <member kind="variable" protection="protected">
      <type>double</type>
      <name>m_DailyNectarSugarLimitMg</name>
      <anchorfile>classLepidoptera__Adult.html</anchorfile>
      <anchor>a269bc1917d838ca1fc3f71f9d0415dc2</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" protection="protected">
      <type>double</type>
      <name>m_NectarSugarConsumedToday</name>
      <anchorfile>classLepidoptera__Adult.html</anchorfile>
      <anchor>a7c0d3ea78c7ce9facd03a7c9c64b5af4</anchor>
      <arglist></arglist>
    </member>
  </compound>
  <compound kind="class">
    <name>Noctua::AdultEggBudget</name>
    <filename>classNoctua_1_1AdultEggBudget.html</filename>
    <member kind="function">
      <type></type>
      <name>AdultEggBudget</name>
      <anchorfile>classNoctua_1_1AdultEggBudget.html</anchorfile>
      <anchor>a6ac735a4d2645b9bfaa4c2c16ed0ba02</anchor>
      <arglist>(int lifetime_eggs, const std::vector&lt; int &gt; &amp;batches)</arglist>
    </member>
    <member kind="function">
      <type>int</type>
      <name>LifetimeEggs</name>
      <anchorfile>classNoctua_1_1AdultEggBudget.html</anchorfile>
      <anchor>a7ce14dda3ace6d52b44854f20a8a76fc</anchor>
      <arglist>() const</arglist>
    </member>
    <member kind="function">
      <type>int</type>
      <name>EggsRemaining</name>
      <anchorfile>classNoctua_1_1AdultEggBudget.html</anchorfile>
      <anchor>abe0de6347e15204f0408dd7294d3180a</anchor>
      <arglist>() const</arglist>
    </member>
    <member kind="function">
      <type>const std::vector&lt; int &gt; &amp;</type>
      <name>Batches</name>
      <anchorfile>classNoctua_1_1AdultEggBudget.html</anchorfile>
      <anchor>a342b0b16deede5609068f8c22cf78da0</anchor>
      <arglist>() const</arglist>
    </member>
    <member kind="function">
      <type>std::size_t</type>
      <name>NextBatchIndex</name>
      <anchorfile>classNoctua_1_1AdultEggBudget.html</anchorfile>
      <anchor>a2647883f3415b11e882e8579a209ceef</anchor>
      <arglist>() const</arglist>
    </member>
    <member kind="function">
      <type>int</type>
      <name>NextBatchEggs</name>
      <anchorfile>classNoctua_1_1AdultEggBudget.html</anchorfile>
      <anchor>ab6e39acc1ee7bc2f5a1f2b858fdf67ec</anchor>
      <arglist>() const</arglist>
    </member>
    <member kind="function">
      <type>bool</type>
      <name>Closed</name>
      <anchorfile>classNoctua_1_1AdultEggBudget.html</anchorfile>
      <anchor>af349b71c9250f79bc336a5cb306d6e0a</anchor>
      <arglist>() const</arglist>
    </member>
    <member kind="function">
      <type>int</type>
      <name>CommitBatch</name>
      <anchorfile>classNoctua_1_1AdultEggBudget.html</anchorfile>
      <anchor>abcd354e25a3ac711e9f5ad499764881d</anchor>
      <arglist>(std::size_t batch_index)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>Close</name>
      <anchorfile>classNoctua_1_1AdultEggBudget.html</anchorfile>
      <anchor>a0f4c6f698e15a5c2d291eedd83462cf0</anchor>
      <arglist>()</arglist>
    </member>
    <member kind="variable" protection="private">
      <type>const int</type>
      <name>m_LifetimeEggs</name>
      <anchorfile>classNoctua_1_1AdultEggBudget.html</anchorfile>
      <anchor>a282af76dbf3cca3b83899d02ed531d62</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" protection="private">
      <type>const std::vector&lt; int &gt;</type>
      <name>m_Batches</name>
      <anchorfile>classNoctua_1_1AdultEggBudget.html</anchorfile>
      <anchor>af8148ebb6385480c4750a020e2e026b2</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" protection="private">
      <type>int</type>
      <name>m_Committed</name>
      <anchorfile>classNoctua_1_1AdultEggBudget.html</anchorfile>
      <anchor>a4e8f032140fc7673a3019cd16021254d</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" protection="private">
      <type>std::size_t</type>
      <name>m_Next</name>
      <anchorfile>classNoctua_1_1AdultEggBudget.html</anchorfile>
      <anchor>a4219143dc3d5642366e5f035ca6e2cde</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" protection="private">
      <type>bool</type>
      <name>m_Closed</name>
      <anchorfile>classNoctua_1_1AdultEggBudget.html</anchorfile>
      <anchor>a3e4b1bbf392147b24123d6a581fffe87</anchor>
      <arglist></arglist>
    </member>
  </compound>
  <compound kind="struct">
    <name>Noctua::AdultEnergy</name>
    <filename>structNoctua_1_1AdultEnergy.html</filename>
    <member kind="variable">
      <type>double</type>
      <name>bodyMassMg</name>
      <anchorfile>structNoctua_1_1AdultEnergy.html</anchorfile>
      <anchor>aec7615e0f0d601a0f9bfc1459926cf01</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>double</type>
      <name>flightPowerW</name>
      <anchorfile>structNoctua_1_1AdultEnergy.html</anchorfile>
      <anchor>abfdc5665f9f0e1fcb8d02378fafe9bdf</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>double</type>
      <name>flightSpeedMPerS</name>
      <anchorfile>structNoctua_1_1AdultEnergy.html</anchorfile>
      <anchor>a679bc45804176c96c12c13ef2779f1e0</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>double</type>
      <name>restingPowerWAt23C</name>
      <anchorfile>structNoctua_1_1AdultEnergy.html</anchorfile>
      <anchor>a1443f8cb5b4da76f501bc58bdf897356</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>double</type>
      <name>restingQ10</name>
      <anchorfile>structNoctua_1_1AdultEnergy.html</anchorfile>
      <anchor>abbddda9b3a3268ec09ba45d6e20e56aa</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>double</type>
      <name>gutVolumeUl</name>
      <anchorfile>structNoctua_1_1AdultEnergy.html</anchorfile>
      <anchor>acafe10546482c513cc5122648026e5de</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>double</type>
      <name>shortTermPoolJ</name>
      <anchorfile>structNoctua_1_1AdultEnergy.html</anchorfile>
      <anchor>af5392cc81634b82ebc7bb57b9c801cb2</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>double</type>
      <name>fatReserveJ</name>
      <anchorfile>structNoctua_1_1AdultEnergy.html</anchorfile>
      <anchor>a794c81ba4297280a16a8a27a8833964b</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>double</type>
      <name>feedingTimeFraction</name>
      <anchorfile>structNoctua_1_1AdultEnergy.html</anchorfile>
      <anchor>a5e9b4785b4bd28a34751a70ef878b0f7</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>double</type>
      <name>perceptionRadiusM</name>
      <anchorfile>structNoctua_1_1AdultEnergy.html</anchorfile>
      <anchor>afd1d64ca5809ee2f0284c6c1ee45e948</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>double</type>
      <name>restingReferenceC</name>
      <anchorfile>structNoctua_1_1AdultEnergy.html</anchorfile>
      <anchor>a41be096de6f557f649656ac82472ea7b</anchor>
      <arglist></arglist>
    </member>
  </compound>
  <compound kind="class">
    <name>Noctua::AdultSchedule</name>
    <filename>classNoctua_1_1AdultSchedule.html</filename>
    <member kind="function">
      <type></type>
      <name>AdultSchedule</name>
      <anchorfile>classNoctua_1_1AdultSchedule.html</anchorfile>
      <anchor>a151fc75ec82e2af4f6527e4a28f4d056</anchor>
      <arglist>(const AdultTimingParameters &amp;timing, const AdultScheduleParameters &amp;schedule, int lifetime_eggs, const std::vector&lt; int &gt; &amp;batches)</arglist>
    </member>
    <member kind="function">
      <type>AdultScheduleOutcome</type>
      <name>AdvanceDay</name>
      <anchorfile>classNoctua_1_1AdultSchedule.html</anchorfile>
      <anchor>a555c98bb39fb65e45e202336c12d30da</anchor>
      <arglist>(const AdultScheduleDay &amp;day)</arglist>
    </member>
    <member kind="function">
      <type>int</type>
      <name>ResolveBatch</name>
      <anchorfile>classNoctua_1_1AdultSchedule.html</anchorfile>
      <anchor>a6d118852a4b6a88d6cd2978b87a67c4d</anchor>
      <arglist>(int day_index, std::size_t batch_index, bool laid)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>CloseReproduction</name>
      <anchorfile>classNoctua_1_1AdultSchedule.html</anchorfile>
      <anchor>a5816ebc1a31ade3d52b863324fbbf195</anchor>
      <arglist>()</arglist>
    </member>
    <member kind="function">
      <type>const AdultTimingState &amp;</type>
      <name>TimingState</name>
      <anchorfile>classNoctua_1_1AdultSchedule.html</anchorfile>
      <anchor>a903bbe1e168872699f35f635fbfabbfa</anchor>
      <arglist>() const</arglist>
    </member>
    <member kind="function">
      <type>const AdultEggBudget &amp;</type>
      <name>EggBudget</name>
      <anchorfile>classNoctua_1_1AdultSchedule.html</anchorfile>
      <anchor>a2e7af868fdac0fc9a444f0b048789546</anchor>
      <arglist>() const</arglist>
    </member>
    <member kind="function">
      <type>std::optional&lt; int &gt;</type>
      <name>FirstLayingDay</name>
      <anchorfile>classNoctua_1_1AdultSchedule.html</anchorfile>
      <anchor>a39ea7eee656c76061bf365f9f8750d82</anchor>
      <arglist>() const</arglist>
    </member>
    <member kind="variable" protection="private">
      <type>AdultTiming</type>
      <name>m_Timing</name>
      <anchorfile>classNoctua_1_1AdultSchedule.html</anchorfile>
      <anchor>a4a2af204ee12425f0e647400a5f53c72</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" protection="private">
      <type>AdultEggBudget</type>
      <name>m_Eggs</name>
      <anchorfile>classNoctua_1_1AdultSchedule.html</anchorfile>
      <anchor>aa9eca0006a2a85851f5c9ee5600d5079</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" protection="private">
      <type>const AdultScheduleParameters</type>
      <name>m_Parameters</name>
      <anchorfile>classNoctua_1_1AdultSchedule.html</anchorfile>
      <anchor>aad4e6dda41166944f93920c4e6fd3dd2</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" protection="private">
      <type>const std::vector&lt; int &gt;</type>
      <name>m_Offsets</name>
      <anchorfile>classNoctua_1_1AdultSchedule.html</anchorfile>
      <anchor>a0018cbf7d28865f9fc09260fa8d531f4</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" protection="private">
      <type>std::optional&lt; int &gt;</type>
      <name>m_PermissionDay</name>
      <anchorfile>classNoctua_1_1AdultSchedule.html</anchorfile>
      <anchor>ad443a15d8c81941c073e0b9b74fbdf11</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" protection="private">
      <type>std::optional&lt; int &gt;</type>
      <name>m_FirstLayingDay</name>
      <anchorfile>classNoctua_1_1AdultSchedule.html</anchorfile>
      <anchor>ac2676ec8f6b3b5fc5127854d49a4b227</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" protection="private">
      <type>std::optional&lt; ScheduledEggBatch &gt;</type>
      <name>m_Pending</name>
      <anchorfile>classNoctua_1_1AdultSchedule.html</anchorfile>
      <anchor>a98ff10dc61db18549540c26dc91e6a4e</anchor>
      <arglist></arglist>
    </member>
  </compound>
  <compound kind="struct">
    <name>Noctua::AdultScheduleDay</name>
    <filename>structNoctua_1_1AdultScheduleDay.html</filename>
    <member kind="variable">
      <type>int</type>
      <name>day_index</name>
      <anchorfile>structNoctua_1_1AdultScheduleDay.html</anchorfile>
      <anchor>a6ace59b500c16472156b729a475a3061</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>double</type>
      <name>day_length_fall_hours</name>
      <anchorfile>structNoctua_1_1AdultScheduleDay.html</anchorfile>
      <anchor>a626ef059fa761bd5497b660e07067d24</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>bool</type>
      <name>activity_allowed</name>
      <anchorfile>structNoctua_1_1AdultScheduleDay.html</anchorfile>
      <anchor>a2f2a7104e1629347c3ab78322e66cdab</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>double</type>
      <name>background_daily_probability</name>
      <anchorfile>structNoctua_1_1AdultScheduleDay.html</anchorfile>
      <anchor>ae0722e9187cfbd95e03c4c51ec55ad6a</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>double</type>
      <name>mortality_draw</name>
      <anchorfile>structNoctua_1_1AdultScheduleDay.html</anchorfile>
      <anchor>ac5bb860f2f3b0080098626647208dd57</anchor>
      <arglist></arglist>
    </member>
  </compound>
  <compound kind="struct">
    <name>Noctua::AdultScheduleOutcome</name>
    <filename>structNoctua_1_1AdultScheduleOutcome.html</filename>
    <member kind="variable">
      <type>AdultTimingOutcome</type>
      <name>timing</name>
      <anchorfile>structNoctua_1_1AdultScheduleOutcome.html</anchorfile>
      <anchor>a3a61218abe31fbb74e42ae1172b527d8</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>bool</type>
      <name>batch_due</name>
      <anchorfile>structNoctua_1_1AdultScheduleOutcome.html</anchorfile>
      <anchor>a81f7a1705897b6636f39f6a50ec596e3</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>std::optional&lt; ScheduledEggBatch &gt;</type>
      <name>request</name>
      <anchorfile>structNoctua_1_1AdultScheduleOutcome.html</anchorfile>
      <anchor>afe763ebdc874be231f4187ca76f41b4c</anchor>
      <arglist></arglist>
    </member>
  </compound>
  <compound kind="struct">
    <name>Noctua::AdultScheduleParameters</name>
    <filename>structNoctua_1_1AdultScheduleParameters.html</filename>
    <member kind="variable">
      <type>int</type>
      <name>maturation_delay_days</name>
      <anchorfile>structNoctua_1_1AdultScheduleParameters.html</anchorfile>
      <anchor>ae51eb0867b560bb341ec8801ea519900</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>int</type>
      <name>laying_window_days</name>
      <anchorfile>structNoctua_1_1AdultScheduleParameters.html</anchorfile>
      <anchor>a5d4aefb04d0c1eb71f952fd72f054a40</anchor>
      <arglist></arglist>
    </member>
  </compound>
  <compound kind="class">
    <name>Noctua::AdultTiming</name>
    <filename>classNoctua_1_1AdultTiming.html</filename>
    <member kind="function">
      <type></type>
      <name>AdultTiming</name>
      <anchorfile>classNoctua_1_1AdultTiming.html</anchorfile>
      <anchor>a654ce0822faa87a9d8a69cbc0b2cf78f</anchor>
      <arglist>(const AdultTimingParameters &amp;parameters)</arglist>
    </member>
    <member kind="function">
      <type>const AdultTimingParameters &amp;</type>
      <name>Parameters</name>
      <anchorfile>classNoctua_1_1AdultTiming.html</anchorfile>
      <anchor>a8cf93ac2b7390d8894ddd0b5806ccf31</anchor>
      <arglist>() const</arglist>
    </member>
    <member kind="function">
      <type>const AdultTimingState &amp;</type>
      <name>State</name>
      <anchorfile>classNoctua_1_1AdultTiming.html</anchorfile>
      <anchor>a308074708893f979b9a92f04cad44da3</anchor>
      <arglist>() const</arglist>
    </member>
    <member kind="function">
      <type>bool</type>
      <name>PhotoperiodPermits</name>
      <anchorfile>classNoctua_1_1AdultTiming.html</anchorfile>
      <anchor>a6864bcc1dbda14a7d18b0bb4d09b82f2</anchor>
      <arglist>(double day_length_fall_hours) const</arglist>
    </member>
    <member kind="function">
      <type>AdultTimingOutcome</type>
      <name>AdvanceDay</name>
      <anchorfile>classNoctua_1_1AdultTiming.html</anchorfile>
      <anchor>a169918ac65bd5652e7efeb3ce1f6b310</anchor>
      <arglist>(const AdultTimingDay &amp;day)</arglist>
    </member>
    <member kind="variable" protection="private">
      <type>AdultTimingParameters</type>
      <name>m_Parameters</name>
      <anchorfile>classNoctua_1_1AdultTiming.html</anchorfile>
      <anchor>a3bef439ccc024588a04cb84cd350d634</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" protection="private">
      <type>AdultTimingState</type>
      <name>m_State</name>
      <anchorfile>classNoctua_1_1AdultTiming.html</anchorfile>
      <anchor>acb17e222056b2959501a7f5375823c7b</anchor>
      <arglist></arglist>
    </member>
  </compound>
  <compound kind="struct">
    <name>Noctua::AdultTimingDay</name>
    <filename>structNoctua_1_1AdultTimingDay.html</filename>
    <member kind="variable">
      <type>int</type>
      <name>day_index</name>
      <anchorfile>structNoctua_1_1AdultTimingDay.html</anchorfile>
      <anchor>ad2d4c55a253cfc2a8c0f795335b2e5c8</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>double</type>
      <name>day_length_fall_hours</name>
      <anchorfile>structNoctua_1_1AdultTimingDay.html</anchorfile>
      <anchor>a2e552a616b5fb480143d62446c5ee5a3</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>bool</type>
      <name>maturation_complete</name>
      <anchorfile>structNoctua_1_1AdultTimingDay.html</anchorfile>
      <anchor>a7c3dd92f6a5f9970fe3cf51853bfc5c6</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>bool</type>
      <name>activity_allowed</name>
      <anchorfile>structNoctua_1_1AdultTimingDay.html</anchorfile>
      <anchor>acd44d6e2d513e5503cd67715c292108d</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>double</type>
      <name>background_daily_probability</name>
      <anchorfile>structNoctua_1_1AdultTimingDay.html</anchorfile>
      <anchor>aa897b1769742f3152cd0063131c604ea</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>double</type>
      <name>mortality_draw</name>
      <anchorfile>structNoctua_1_1AdultTimingDay.html</anchorfile>
      <anchor>a2337c682a1e9f66a5846bfd61d6cf7b5</anchor>
      <arglist></arglist>
    </member>
  </compound>
  <compound kind="struct">
    <name>Noctua::AdultTimingOutcome</name>
    <filename>structNoctua_1_1AdultTimingOutcome.html</filename>
    <member kind="variable">
      <type>bool</type>
      <name>permission_granted_today</name>
      <anchorfile>structNoctua_1_1AdultTimingOutcome.html</anchorfile>
      <anchor>a89035a64b5a91fa29b7b44fd0579a9c2</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>bool</type>
      <name>matured_today</name>
      <anchorfile>structNoctua_1_1AdultTimingOutcome.html</anchorfile>
      <anchor>a0bf9b7a29264c80174b8c81647bd2441</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>bool</type>
      <name>reproductive_activity_allowed</name>
      <anchorfile>structNoctua_1_1AdultTimingOutcome.html</anchorfile>
      <anchor>a2070fb9a5ffb413572d21853cf0ddd5f</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>AdultTimingDeath</type>
      <name>death</name>
      <anchorfile>structNoctua_1_1AdultTimingOutcome.html</anchorfile>
      <anchor>a87660896371d754a1c39d0d4d72a2e9e</anchor>
      <arglist></arglist>
    </member>
  </compound>
  <compound kind="struct">
    <name>Noctua::AdultTimingParameters</name>
    <filename>structNoctua_1_1AdultTimingParameters.html</filename>
    <member kind="variable">
      <type>double</type>
      <name>photoperiod_release_fall_hours</name>
      <anchorfile>structNoctua_1_1AdultTimingParameters.html</anchorfile>
      <anchor>ac02482dbd9050306ee66f45cad3fd163</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>int</type>
      <name>reproductive_active_days</name>
      <anchorfile>structNoctua_1_1AdultTimingParameters.html</anchorfile>
      <anchor>a867b22f2a90bf604d4fbe2e28e416fd2</anchor>
      <arglist></arglist>
    </member>
  </compound>
  <compound kind="struct">
    <name>Noctua::AdultTimingState</name>
    <filename>structNoctua_1_1AdultTimingState.html</filename>
    <member kind="variable">
      <type>int</type>
      <name>calendar_days_processed</name>
      <anchorfile>structNoctua_1_1AdultTimingState.html</anchorfile>
      <anchor>ac0c6fb9f7d0c585af07fad60df91f906</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>int</type>
      <name>reproductive_active_days_used</name>
      <anchorfile>structNoctua_1_1AdultTimingState.html</anchorfile>
      <anchor>af8232f48902c56c625892878fdf4ef8a</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>bool</type>
      <name>photoperiod_permitted</name>
      <anchorfile>structNoctua_1_1AdultTimingState.html</anchorfile>
      <anchor>a28c5cf6d17635a5e2a0e9bdeed1a2f5a</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>bool</type>
      <name>mature</name>
      <anchorfile>structNoctua_1_1AdultTimingState.html</anchorfile>
      <anchor>ab1d7f6452e18a0f162e2b3590072523d</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>AdultTimingDeath</type>
      <name>death</name>
      <anchorfile>structNoctua_1_1AdultTimingState.html</anchorfile>
      <anchor>a40a2ef6b6335f9b9cbdbde18832eec4a</anchor>
      <arglist></arglist>
    </member>
  </compound>
  <compound kind="struct">
    <name>Noctua::DensityMortalityParameters</name>
    <filename>structNoctua_1_1DensityMortalityParameters.html</filename>
    <member kind="variable">
      <type>double</type>
      <name>baseline_daily_probability</name>
      <anchorfile>structNoctua_1_1DensityMortalityParameters.html</anchorfile>
      <anchor>af32618193ebfda239a2422e929c727a9</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>double</type>
      <name>density_coefficient</name>
      <anchorfile>structNoctua_1_1DensityMortalityParameters.html</anchorfile>
      <anchor>acc0c4e0552c0553f4a63268501f9f346</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>double</type>
      <name>density_exponent</name>
      <anchorfile>structNoctua_1_1DensityMortalityParameters.html</anchorfile>
      <anchor>a14c0bdf82bbfd4c85e9849447235b701</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>DensityMortalityForm</type>
      <name>form</name>
      <anchorfile>structNoctua_1_1DensityMortalityParameters.html</anchorfile>
      <anchor>a38883eb89be579a4e526f9d1e9f06a99</anchor>
      <arglist></arglist>
    </member>
  </compound>
  <compound kind="struct">
    <name>Noctua::EggMortalityParameters</name>
    <filename>structNoctua_1_1EggMortalityParameters.html</filename>
    <member kind="variable">
      <type>double</type>
      <name>background_daily_probability</name>
      <anchorfile>structNoctua_1_1EggMortalityParameters.html</anchorfile>
      <anchor>a01ba4c51e05ce9329b8b26405810f818</anchor>
      <arglist></arglist>
    </member>
  </compound>
  <compound kind="struct">
    <name>Noctua::ImmatureMoistureParameters</name>
    <filename>structNoctua_1_1ImmatureMoistureParameters.html</filename>
    <member kind="variable">
      <type>MoistureSurvivalParameters</type>
      <name>developing_larvae</name>
      <anchorfile>structNoctua_1_1ImmatureMoistureParameters.html</anchorfile>
      <anchor>a940fcb075a5c7b43346919572c8c2e27</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>PrepupalMoistureStrengths</type>
      <name>prepupae</name>
      <anchorfile>structNoctua_1_1ImmatureMoistureParameters.html</anchorfile>
      <anchor>a42dee6e255e82951ad6e6d110b1bb75f</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>MoistureSurvivalParameters</type>
      <name>pupae</name>
      <anchorfile>structNoctua_1_1ImmatureMoistureParameters.html</anchorfile>
      <anchor>a4a9cd2883217a4b774b8d89c4578e843</anchor>
      <arglist></arglist>
    </member>
  </compound>
  <compound kind="struct">
    <name>Noctua::LarvalColdMortalityParameters</name>
    <filename>structNoctua_1_1LarvalColdMortalityParameters.html</filename>
    <member kind="variable">
      <type>double</type>
      <name>upper_temperature</name>
      <anchorfile>structNoctua_1_1LarvalColdMortalityParameters.html</anchorfile>
      <anchor>a2d150b7678c8405e8db3372f61429ba1</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>double</type>
      <name>daily_probability</name>
      <anchorfile>structNoctua_1_1LarvalColdMortalityParameters.html</anchorfile>
      <anchor>aca33645abaa3f674591082d95e57b357</anchor>
      <arglist></arglist>
    </member>
  </compound>
  <compound kind="struct">
    <name>Noctua::LarvalDevelopmentState</name>
    <filename>structNoctua_1_1LarvalDevelopmentState.html</filename>
    <member kind="variable">
      <type>LarvalStage</type>
      <name>stage</name>
      <anchorfile>structNoctua_1_1LarvalDevelopmentState.html</anchorfile>
      <anchor>a3caf16e57f5bfd133d60717dbe7b2940</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>double</type>
      <name>progress</name>
      <anchorfile>structNoctua_1_1LarvalDevelopmentState.html</anchorfile>
      <anchor>abee372c08330a062937bc4966cfdceb6</anchor>
      <arglist></arglist>
    </member>
  </compound>
  <compound kind="struct">
    <name>Noctua::LifetimeEggDistribution</name>
    <filename>structNoctua_1_1LifetimeEggDistribution.html</filename>
    <member kind="variable">
      <type>int</type>
      <name>minimum</name>
      <anchorfile>structNoctua_1_1LifetimeEggDistribution.html</anchorfile>
      <anchor>a701e22478c3a8663d0442c24fdf3815e</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>int</type>
      <name>maximum</name>
      <anchorfile>structNoctua_1_1LifetimeEggDistribution.html</anchorfile>
      <anchor>aa2bd4b31d51371ed962901b164c984cd</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>double</type>
      <name>alpha</name>
      <anchorfile>structNoctua_1_1LifetimeEggDistribution.html</anchorfile>
      <anchor>acaa72df434d111d21372395db6b5b95e</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>double</type>
      <name>beta</name>
      <anchorfile>structNoctua_1_1LifetimeEggDistribution.html</anchorfile>
      <anchor>a428b5e37905c22d3662fcb5264359d6e</anchor>
      <arglist></arglist>
    </member>
  </compound>
  <compound kind="struct">
    <name>Noctua::MoistureExposure</name>
    <filename>structNoctua_1_1MoistureExposure.html</filename>
    <member kind="variable">
      <type>MoistureExposureStatus</type>
      <name>status</name>
      <anchorfile>structNoctua_1_1MoistureExposure.html</anchorfile>
      <anchor>a88282ad3f36bc74ecd29275ab17b69cc</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>std::optional&lt; MoistureObservation &gt;</type>
      <name>observation</name>
      <anchorfile>structNoctua_1_1MoistureExposure.html</anchorfile>
      <anchor>ad73dff94afcc75785969fdf48aa1cbb8</anchor>
      <arglist></arglist>
    </member>
  </compound>
  <compound kind="struct">
    <name>Noctua::MoistureObservation</name>
    <filename>structNoctua_1_1MoistureObservation.html</filename>
    <member kind="variable">
      <type>double</type>
      <name>suction_mpa</name>
      <anchorfile>structNoctua_1_1MoistureObservation.html</anchorfile>
      <anchor>af9baf7903a321881e65280f2ccd6caf5</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>double</type>
      <name>theta</name>
      <anchorfile>structNoctua_1_1MoistureObservation.html</anchorfile>
      <anchor>ab490461e81a724daac7471db3943f98c</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>long</type>
      <name>read_date</name>
      <anchorfile>structNoctua_1_1MoistureObservation.html</anchorfile>
      <anchor>a3f8ac3ddfaab80398c88ba5f14f57e93</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>int</type>
      <name>cell_anchor_x</name>
      <anchorfile>structNoctua_1_1MoistureObservation.html</anchorfile>
      <anchor>aec3b3749ef3aec28ba65661c9a83305c</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>int</type>
      <name>cell_anchor_y</name>
      <anchorfile>structNoctua_1_1MoistureObservation.html</anchorfile>
      <anchor>a887cb271de34e5b621836664cb866677</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>MoistureNumericalBoundary</type>
      <name>numerical_boundary</name>
      <anchorfile>structNoctua_1_1MoistureObservation.html</anchorfile>
      <anchor>a6487e6a6c1adf8dd5e51f1f2e333bcb0</anchor>
      <arglist></arglist>
    </member>
  </compound>
  <compound kind="struct">
    <name>Noctua::MoistureSurvivalParameters</name>
    <filename>structNoctua_1_1MoistureSurvivalParameters.html</filename>
    <member kind="variable">
      <type>double</type>
      <name>wet_edge_mpa</name>
      <anchorfile>structNoctua_1_1MoistureSurvivalParameters.html</anchorfile>
      <anchor>a322e9620ec192899ad20d158891a777f</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>double</type>
      <name>dry_edge_mpa</name>
      <anchorfile>structNoctua_1_1MoistureSurvivalParameters.html</anchorfile>
      <anchor>a4a2941ccdd067e3ccd3b217094bd75ba</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>double</type>
      <name>wet_hazard_per_day</name>
      <anchorfile>structNoctua_1_1MoistureSurvivalParameters.html</anchorfile>
      <anchor>a8a744e3e8181fc55009da0d3e92ab604</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>double</type>
      <name>dry_hazard_per_day</name>
      <anchorfile>structNoctua_1_1MoistureSurvivalParameters.html</anchorfile>
      <anchor>a03695d1728272fd168d0d9d2f1eb7f71</anchor>
      <arglist></arglist>
    </member>
  </compound>
  <compound kind="struct">
    <name>Noctua::PatchNectar</name>
    <filename>structNoctua_1_1PatchNectar.html</filename>
    <member kind="variable">
      <type>double</type>
      <name>sugarMg</name>
      <anchorfile>structNoctua_1_1PatchNectar.html</anchorfile>
      <anchor>a768d490dcefb7b3ccd60241d6a53e6e2</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>double</type>
      <name>sugarDensityMgPerM2</name>
      <anchorfile>structNoctua_1_1PatchNectar.html</anchorfile>
      <anchor>aeb9316de374441a7a1024132cafd79a5</anchor>
      <arglist></arglist>
    </member>
  </compound>
  <compound kind="struct">
    <name>Noctua::PrepupalMoistureStrengths</name>
    <filename>structNoctua_1_1PrepupalMoistureStrengths.html</filename>
    <member kind="variable">
      <type>double</type>
      <name>wet_hazard_per_day</name>
      <anchorfile>structNoctua_1_1PrepupalMoistureStrengths.html</anchorfile>
      <anchor>a906be3731089af6bf17c90773a070542</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>double</type>
      <name>dry_hazard_per_day</name>
      <anchorfile>structNoctua_1_1PrepupalMoistureStrengths.html</anchorfile>
      <anchor>ac6ceadf893e750c7ffe660e767ea5f79</anchor>
      <arglist></arglist>
    </member>
  </compound>
  <compound kind="struct">
    <name>Noctua::PupalMortalityParameters</name>
    <filename>structNoctua_1_1PupalMortalityParameters.html</filename>
    <member kind="variable">
      <type>double</type>
      <name>above_zero</name>
      <anchorfile>structNoctua_1_1PupalMortalityParameters.html</anchorfile>
      <anchor>a422601c993051b968e212c8124cb411b</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>double</type>
      <name>minus_five_to_zero</name>
      <anchorfile>structNoctua_1_1PupalMortalityParameters.html</anchorfile>
      <anchor>a72d427cdd88788566185118d6b315ad8</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>double</type>
      <name>minus_ten_to_minus_five</name>
      <anchorfile>structNoctua_1_1PupalMortalityParameters.html</anchorfile>
      <anchor>a203205fada872f5d06e331caad386754</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>double</type>
      <name>at_or_below_minus_ten</name>
      <anchorfile>structNoctua_1_1PupalMortalityParameters.html</anchorfile>
      <anchor>a45426d3cada41aa6a92a85c292851d28</anchor>
      <arglist></arglist>
    </member>
  </compound>
  <compound kind="struct">
    <name>Noctua::ScheduledEggBatch</name>
    <filename>structNoctua_1_1ScheduledEggBatch.html</filename>
    <member kind="variable">
      <type>int</type>
      <name>day_index</name>
      <anchorfile>structNoctua_1_1ScheduledEggBatch.html</anchorfile>
      <anchor>a5a8904704788e5623933e64e383b283a</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>std::size_t</type>
      <name>batch_index</name>
      <anchorfile>structNoctua_1_1ScheduledEggBatch.html</anchorfile>
      <anchor>ad21e2a178d1fe28471ae2a5fda6ac049</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>int</type>
      <name>eggs</name>
      <anchorfile>structNoctua_1_1ScheduledEggBatch.html</anchorfile>
      <anchor>ac931672016171184916e2e3098b82a90</anchor>
      <arglist></arglist>
    </member>
  </compound>
  <compound kind="struct">
    <name>Noctua::ThermalSurvivalParameters</name>
    <filename>structNoctua_1_1ThermalSurvivalParameters.html</filename>
    <member kind="variable">
      <type>double</type>
      <name>intercept</name>
      <anchorfile>structNoctua_1_1ThermalSurvivalParameters.html</anchorfile>
      <anchor>a8f0438873760b8f25a81e8d35b490e5a</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>double</type>
      <name>linear</name>
      <anchorfile>structNoctua_1_1ThermalSurvivalParameters.html</anchorfile>
      <anchor>a25cea0513cd6a525399e80a6576437fe</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>double</type>
      <name>quadratic</name>
      <anchorfile>structNoctua_1_1ThermalSurvivalParameters.html</anchorfile>
      <anchor>a7a754ea5493e22ccb2d2ba1cd5882838</anchor>
      <arglist></arglist>
    </member>
  </compound>
  <compound kind="class">
    <name>Noctua_Base</name>
    <filename>classNoctua__Base.html</filename>
    <member kind="function">
      <type></type>
      <name>Noctua_Base</name>
      <anchorfile>classNoctua__Base.html</anchorfile>
      <anchor>a897c3feb3f727a1abf7219b61849675c</anchor>
      <arglist>(int x, int y, Landscape *landscape, Noctua_Population_Manager *manager)</arglist>
    </member>
    <member kind="function">
      <type>int</type>
      <name>WhatState</name>
      <anchorfile>classNoctua__Base.html</anchorfile>
      <anchor>ad9408bcfb8006988d03f306a20c78df8</anchor>
      <arglist>() override</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>BeginStep</name>
      <anchorfile>classNoctua__Base.html</anchorfile>
      <anchor>ae122d967ba27be697095589ddc402c0c</anchor>
      <arglist>() override</arglist>
    </member>
    <member kind="function">
      <type>bool</type>
      <name>OnFarmEvent</name>
      <anchorfile>classNoctua__Base.html</anchorfile>
      <anchor>a62dca88e7aa2a1114c4c65c74afc36c6</anchor>
      <arglist>(FarmToDo event) override</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>MarkMoistureAssessedToday</name>
      <anchorfile>classNoctua__Base.html</anchorfile>
      <anchor>a119223d6ca64a864df9b541fbd233206</anchor>
      <arglist>()</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>SetCarriedDayFraction</name>
      <anchorfile>classNoctua__Base.html</anchorfile>
      <anchor>a25167cbae517849a2600ca5bd8a18a6a</anchor>
      <arglist>(double share)</arglist>
    </member>
    <member kind="function" static="yes">
      <type>static void</type>
      <name>SetParameterValues</name>
      <anchorfile>classNoctua__Base.html</anchorfile>
      <anchor>a6921f884096030b2a284988295c703fd</anchor>
      <arglist>()</arglist>
    </member>
    <member kind="variable" static="yes">
      <type>static std::optional&lt; Noctua::ImmatureMoistureParameters &gt;</type>
      <name>m_Moisture</name>
      <anchorfile>classNoctua__Base.html</anchorfile>
      <anchor>a126548c3b1acecc11dc2bb5bc5518af9</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" static="yes">
      <type>static double</type>
      <name>m_SoilSuctionScale</name>
      <anchorfile>classNoctua__Base.html</anchorfile>
      <anchor>aa0820f1e9ae2c72921b2f07b60fdb050</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" static="yes">
      <type>static double</type>
      <name>m_CultivationMortality</name>
      <anchorfile>classNoctua__Base.html</anchorfile>
      <anchor>af4548540817304b9d33b42f3eb1cdb91</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" static="yes">
      <type>static double</type>
      <name>m_DevelopmentRateSd</name>
      <anchorfile>classNoctua__Base.html</anchorfile>
      <anchor>a486d083d598df32cda5f43108b015d6c</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" static="yes">
      <type>static int</type>
      <name>m_WinterOnsetDay</name>
      <anchorfile>classNoctua__Base.html</anchorfile>
      <anchor>a1f3a56765b0d2ccad36d277b7883b353</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" static="yes">
      <type>static std::vector&lt; bool &gt;</type>
      <name>m_CultivationOperations</name>
      <anchorfile>classNoctua__Base.html</anchorfile>
      <anchor>a96ee788425a2ae9d297364165f907927</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" static="yes">
      <type>static std::vector&lt; bool &gt;</type>
      <name>m_HostElementTypes</name>
      <anchorfile>classNoctua__Base.html</anchorfile>
      <anchor>ae026b9dcf0666e81fa463bc6261bc04f</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" static="yes">
      <type>static int</type>
      <name>m_WaterCellSearchRadiusM</name>
      <anchorfile>classNoctua__Base.html</anchorfile>
      <anchor>a090474c6c617777820f78413b7244f35</anchor>
      <arglist></arglist>
    </member>
    <member kind="function" protection="protected" virtualness="pure">
      <type>virtual Noctua::WinterImmatureStage</type>
      <name>WinterStage</name>
      <anchorfile>classNoctua__Base.html</anchorfile>
      <anchor>afc87a54d680d171adba822f08aea1a35</anchor>
      <arglist>() const =0</arglist>
    </member>
    <member kind="function" protection="protected">
      <type>double</type>
      <name>MoistureSurvival</name>
      <anchorfile>classNoctua__Base.html</anchorfile>
      <anchor>ab8c1f48e53c120bfb25f01f32fb385e2</anchor>
      <arglist>(const Noctua::MoistureSurvivalParameters &amp;parameters)</arglist>
    </member>
    <member kind="function" protection="protected">
      <type>bool</type>
      <name>CanProcessDay</name>
      <anchorfile>classNoctua__Base.html</anchorfile>
      <anchor>a31639ac0b88ea464f2bcc7f3948cc3d8</anchor>
      <arglist>() const</arglist>
    </member>
    <member kind="function" protection="protected">
      <type>NoctuaState</type>
      <name>st_Dying</name>
      <anchorfile>classNoctua__Base.html</anchorfile>
      <anchor>abf065278e27af77b86c2ee2e610250b4</anchor>
      <arglist>()</arglist>
    </member>
    <member kind="function" protection="protected">
      <type>NoctuaState</type>
      <name>st_Removing</name>
      <anchorfile>classNoctua__Base.html</anchorfile>
      <anchor>a1d3c6cb7ee0832d3285d734b5cde7bb8</anchor>
      <arglist>()</arglist>
    </member>
    <member kind="function" protection="protected">
      <type>void</type>
      <name>PassPesticideTo</name>
      <anchorfile>classNoctua__Base.html</anchorfile>
      <anchor>a3d28dac89633566af78ca1015500685e</anchor>
      <arglist>(Noctua_Base *successor)</arglist>
    </member>
    <member kind="function" protection="protected">
      <type>void</type>
      <name>PassPesticideTo</name>
      <anchorfile>classNoctua__Base.html</anchorfile>
      <anchor>aa9a58da88844ed6f191802a05a6c1421</anchor>
      <arglist>(Noctua_Female *female)</arglist>
    </member>
    <member kind="function" protection="protected">
      <type>double</type>
      <name>TakeCarriedDayFraction</name>
      <anchorfile>classNoctua__Base.html</anchorfile>
      <anchor>a3b023a61f9d8cee9ac6cd95012f7b451</anchor>
      <arglist>()</arglist>
    </member>
    <member kind="function" protection="protected" static="yes">
      <type>static double</type>
      <name>DrawDevelopmentRateMultiplier</name>
      <anchorfile>classNoctua__Base.html</anchorfile>
      <anchor>a3d5fe89f0fbe138b7f553197ad0ddc9e</anchor>
      <arglist>()</arglist>
    </member>
    <member kind="variable" protection="protected">
      <type>Pollinator::ImmaturePesticideResponse</type>
      <name>m_PesticideResponse</name>
      <anchorfile>classNoctua__Base.html</anchorfile>
      <anchor>a808ec04835be361965e56aebba9f0cc6</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" protection="protected">
      <type>NoctuaState</type>
      <name>m_NoctuaState</name>
      <anchorfile>classNoctua__Base.html</anchorfile>
      <anchor>a9c24337773cd22a88b7acdb00a607774</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" protection="protected">
      <type>Noctua_Population_Manager *</type>
      <name>m_OurPopulationManager</name>
      <anchorfile>classNoctua__Base.html</anchorfile>
      <anchor>afea33b4cdc52ff08e686a6028ab0264c</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" protection="protected">
      <type>int</type>
      <name>m_MoistureAssessedDay</name>
      <anchorfile>classNoctua__Base.html</anchorfile>
      <anchor>a6947f296afcf033dc6a25b43205549cf</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" protection="protected">
      <type>double</type>
      <name>m_CarriedDayFraction</name>
      <anchorfile>classNoctua__Base.html</anchorfile>
      <anchor>a440c7b350f8fe214df9f0fb18733b92a</anchor>
      <arglist></arglist>
    </member>
  </compound>
  <compound kind="class">
    <name>Noctua_EggBatch</name>
    <filename>classNoctua__EggBatch.html</filename>
    <base>Noctua_Base</base>
    <member kind="function">
      <type></type>
      <name>Noctua_EggBatch</name>
      <anchorfile>classNoctua__EggBatch.html</anchorfile>
      <anchor>afeebefccdfb040ab0d6897143ff26af6</anchor>
      <arglist>(int x, int y, Landscape *landscape, Noctua_Population_Manager *manager, double progress=0.0, int eggs=1)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>Step</name>
      <anchorfile>classNoctua__EggBatch.html</anchorfile>
      <anchor>aa6ecd53d6dd5e25fa500a9857be5b301</anchor>
      <arglist>() override</arglist>
    </member>
    <member kind="function">
      <type>double</type>
      <name>DevelopmentProgress</name>
      <anchorfile>classNoctua__EggBatch.html</anchorfile>
      <anchor>a0563cdd9f5c5c324d87f17e4e2d2ab70</anchor>
      <arglist>() const</arglist>
    </member>
    <member kind="function">
      <type>int</type>
      <name>EggCount</name>
      <anchorfile>classNoctua__EggBatch.html</anchorfile>
      <anchor>a4bf4831c2a3eaf1d9a978c405ba198b6</anchor>
      <arglist>() const</arglist>
    </member>
    <member kind="function">
      <type>bool</type>
      <name>OnFarmEvent</name>
      <anchorfile>classNoctua__EggBatch.html</anchorfile>
      <anchor>ac3c43305cb82d9767635e9df6cd64ce6</anchor>
      <arglist>(FarmToDo event) override</arglist>
    </member>
    <member kind="function" static="yes">
      <type>static void</type>
      <name>SetParameterValues</name>
      <anchorfile>classNoctua__EggBatch.html</anchorfile>
      <anchor>af3f009314a8eba550120093959017e69</anchor>
      <arglist>()</arglist>
    </member>
    <member kind="variable" static="yes">
      <type>static Noctua::EggMortalityParameters</type>
      <name>m_EggMortality</name>
      <anchorfile>classNoctua__EggBatch.html</anchorfile>
      <anchor>adc08272f9ed20644b0c2a85495198f46</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" static="yes">
      <type>static ThermalPerformanceParameters</type>
      <name>m_DevelopmentCurve</name>
      <anchorfile>classNoctua__EggBatch.html</anchorfile>
      <anchor>adc2ae0d6f3f5841af9eb6a24d4dc260a</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" static="yes">
      <type>static double</type>
      <name>m_DevelopmentCutoffC</name>
      <anchorfile>classNoctua__EggBatch.html</anchorfile>
      <anchor>a1ee117661ca6461d38ce37ad9a34384e</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" static="yes">
      <type>static Noctua::ThermalSurvivalParameters</type>
      <name>m_ThermalSurvival</name>
      <anchorfile>classNoctua__EggBatch.html</anchorfile>
      <anchor>a072196dfdd0533dfd51a9c6c9404a156</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" static="yes">
      <type>static Pollinator::ImmaturePesticideParameters</type>
      <name>m_EggPesticide</name>
      <anchorfile>classNoctua__EggBatch.html</anchorfile>
      <anchor>aabd0ea3c7ea881c12d8b21f1845437a7</anchor>
      <arglist></arglist>
    </member>
    <member kind="function" protection="private">
      <type>NoctuaState</type>
      <name>st_Develop</name>
      <anchorfile>classNoctua__EggBatch.html</anchorfile>
      <anchor>a5730600c25b21ce291976818654a003a</anchor>
      <arglist>()</arglist>
    </member>
    <member kind="function" protection="private">
      <type>int</type>
      <name>PesticideDeaths</name>
      <anchorfile>classNoctua__EggBatch.html</anchorfile>
      <anchor>a27fbd85cf981b7e2ddf9216fa3bce32e</anchor>
      <arglist>()</arglist>
    </member>
    <member kind="function" protection="private">
      <type>int</type>
      <name>DeathsToday</name>
      <anchorfile>classNoctua__EggBatch.html</anchorfile>
      <anchor>aad83e54c89de67230333a64d440a017d</anchor>
      <arglist>()</arglist>
    </member>
    <member kind="function" protection="private">
      <type>bool</type>
      <name>RemoveEggs</name>
      <anchorfile>classNoctua__EggBatch.html</anchorfile>
      <anchor>ab33ed0a92105d6f489a296e707775114</anchor>
      <arglist>(int deaths)</arglist>
    </member>
    <member kind="function" protection="private">
      <type>Noctua::WinterImmatureStage</type>
      <name>WinterStage</name>
      <anchorfile>classNoctua__EggBatch.html</anchorfile>
      <anchor>a26b9b163ad718bee0e07510d9cce7606</anchor>
      <arglist>() const override</arglist>
    </member>
    <member kind="function" protection="private">
      <type>NoctuaState</type>
      <name>st_Hatch</name>
      <anchorfile>classNoctua__EggBatch.html</anchorfile>
      <anchor>a6c8fc671057a0f044d32da16efe81536</anchor>
      <arglist>()</arglist>
    </member>
    <member kind="variable" protection="private">
      <type>double</type>
      <name>m_Progress</name>
      <anchorfile>classNoctua__EggBatch.html</anchorfile>
      <anchor>a39fa190a26afe73c0f774c2963a08379</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" protection="private">
      <type>double</type>
      <name>m_SurplusDayFraction</name>
      <anchorfile>classNoctua__EggBatch.html</anchorfile>
      <anchor>a7a3465c3cbe6c3c3018f9b6c7a379f13</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" protection="private">
      <type>int</type>
      <name>m_EggCount</name>
      <anchorfile>classNoctua__EggBatch.html</anchorfile>
      <anchor>a039318a1f4a5a2392a50962a948140df</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" protection="private" static="yes">
      <type>static double</type>
      <name>m_KillTemperature</name>
      <anchorfile>classNoctua__EggBatch.html</anchorfile>
      <anchor>a5c1b25a47b02d40a2f37ed1fda151664</anchor>
      <arglist></arglist>
    </member>
  </compound>
  <compound kind="class">
    <name>Noctua_Female</name>
    <filename>classNoctua__Female.html</filename>
    <base>Lepidoptera_Adult</base>
    <class kind="struct">Noctua_Female::LightCapture</class>
    <class kind="struct">Noctua_Female::Allocation</class>
    <member kind="function">
      <type></type>
      <name>Noctua_Female</name>
      <anchorfile>classNoctua__Female.html</anchorfile>
      <anchor>abc8e24a2f39721078e1b007e4c4364ac</anchor>
      <arglist>(int x, int y, Landscape *landscape, Noctua_Population_Manager *manager, const Noctua::AdultTimingParameters &amp;timing, const Noctua::AdultScheduleParameters &amp;schedule, int eggs, const std::vector&lt; int &gt; &amp;batches, double aestivation_temperature_c)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>KillThis</name>
      <anchorfile>classNoctua__Female.html</anchorfile>
      <anchor>a4e6e62d12e5271775f6c031eb8ba5d64</anchor>
      <arglist>() override</arglist>
    </member>
    <member kind="function">
      <type>const Noctua::AdultSchedule &amp;</type>
      <name>Schedule</name>
      <anchorfile>classNoctua__Female.html</anchorfile>
      <anchor>a34f9852e40e63467747fa70075111344</anchor>
      <arglist>() const</arglist>
    </member>
    <member kind="function">
      <type>double</type>
      <name>NectarSugarTonightMg</name>
      <anchorfile>classNoctua__Female.html</anchorfile>
      <anchor>ac6208a3dc3cb83620948cc693b97bc0b</anchor>
      <arglist>() const</arglist>
    </member>
    <member kind="function">
      <type>double</type>
      <name>NectarSugarTotalMg</name>
      <anchorfile>classNoctua__Female.html</anchorfile>
      <anchor>afa05739c15d10005c4010a6d8330aa6c</anchor>
      <arglist>() const</arglist>
    </member>
    <member kind="function">
      <type>int</type>
      <name>MovesTonight</name>
      <anchorfile>classNoctua__Female.html</anchorfile>
      <anchor>ac59f64df200f365eafca49ca723e4d3b</anchor>
      <arglist>() const</arglist>
    </member>
    <member kind="function">
      <type>double</type>
      <name>DistanceRemainingM</name>
      <anchorfile>classNoctua__Female.html</anchorfile>
      <anchor>a2ebf11b3839a309ab2a08f8090a0b931</anchor>
      <arglist>() const</arglist>
    </member>
    <member kind="function">
      <type>int</type>
      <name>MarkX</name>
      <anchorfile>classNoctua__Female.html</anchorfile>
      <anchor>a5257636cb16df70d15a2985859131691</anchor>
      <arglist>() const</arglist>
    </member>
    <member kind="function">
      <type>int</type>
      <name>MarkY</name>
      <anchorfile>classNoctua__Female.html</anchorfile>
      <anchor>a247d71036185475297d770d100e528f1</anchor>
      <arglist>() const</arglist>
    </member>
    <member kind="function">
      <type>bool</type>
      <name>AestivatingToday</name>
      <anchorfile>classNoctua__Female.html</anchorfile>
      <anchor>a72f0f0c7bd3076e2ca794068a698ffc0</anchor>
      <arglist>() const</arglist>
    </member>
    <member kind="function">
      <type>double</type>
      <name>AestivationTemperatureC</name>
      <anchorfile>classNoctua__Female.html</anchorfile>
      <anchor>afd2eee02f9a59f6143bb22a2c3eed6d2</anchor>
      <arglist>() const</arglist>
    </member>
    <member kind="function">
      <type>const std::array&lt; LightCapture, 40 &gt; &amp;</type>
      <name>LightCaptures</name>
      <anchorfile>classNoctua__Female.html</anchorfile>
      <anchor>ac9f137875bb4d6d5adff6a84815bd372</anchor>
      <arglist>() const</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>RecordLightCapture</name>
      <anchorfile>classNoctua__Female.html</anchorfile>
      <anchor>a596985443e592ea3e0ce13161f5fa481</anchor>
      <arglist>(int day, int x, int y)</arglist>
    </member>
    <member kind="function" static="yes">
      <type>static const Pollinator::EnergyParameters &amp;</type>
      <name>SharedEnergyParameters</name>
      <anchorfile>classNoctua__Female.html</anchorfile>
      <anchor>a2596c975f2a5918b88fb258418ca7687</anchor>
      <arglist>()</arglist>
    </member>
    <member kind="function" static="yes">
      <type>static const Noctua::AdultEnergy &amp;</type>
      <name>EnergySettings</name>
      <anchorfile>classNoctua__Female.html</anchorfile>
      <anchor>aff4cfb879cc8623a85c50a73e82de005</anchor>
      <arglist>()</arglist>
    </member>
    <member kind="function" static="yes">
      <type>static void</type>
      <name>SetParameterValues</name>
      <anchorfile>classNoctua__Female.html</anchorfile>
      <anchor>ad6dde208e45b6654a11899eae0fdd424</anchor>
      <arglist>()</arglist>
    </member>
    <member kind="function" static="yes">
      <type>static const Pollinator::PesticideParameters &amp;</type>
      <name>PesticideParameters</name>
      <anchorfile>classNoctua__Female.html</anchorfile>
      <anchor>a099f5505c3383ba000a175c6eca04a92</anchor>
      <arglist>()</arglist>
    </member>
    <member kind="function" static="yes">
      <type>static double</type>
      <name>FlowerCompetitionShare</name>
      <anchorfile>classNoctua__Female.html</anchorfile>
      <anchor>a58b04263b3ac2cf360c63be2560ccbf8</anchor>
      <arglist>()</arglist>
    </member>
    <member kind="function" static="yes">
      <type>static double</type>
      <name>NightlyDispersalDistance</name>
      <anchorfile>classNoctua__Female.html</anchorfile>
      <anchor>ada9e8f006852089478cd6b19a37c9bf2</anchor>
      <arglist>()</arglist>
    </member>
    <member kind="function" static="yes">
      <type>static Allocation</type>
      <name>DrawAllocation</name>
      <anchorfile>classNoctua__Female.html</anchorfile>
      <anchor>aad0f2833e2ade62b50415322881c357f</anchor>
      <arglist>()</arglist>
    </member>
    <member kind="variable" static="yes">
      <type>static double</type>
      <name>m_AdultDailyMortality</name>
      <anchorfile>classNoctua__Female.html</anchorfile>
      <anchor>a98bdd74515ca2ffd99282952965fadfb</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" static="yes">
      <type>static double</type>
      <name>m_PhotoperiodFallMeanHours</name>
      <anchorfile>classNoctua__Female.html</anchorfile>
      <anchor>a14bfca71f179b1390a014f4decf41212</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" static="yes">
      <type>static double</type>
      <name>m_PhotoperiodFallSdHours</name>
      <anchorfile>classNoctua__Female.html</anchorfile>
      <anchor>a5c83447482897827572622b253548a78</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" static="yes">
      <type>static double</type>
      <name>m_PhotoperiodFallMinimumHours</name>
      <anchorfile>classNoctua__Female.html</anchorfile>
      <anchor>a75bfcdd1cdd4b274687dc4ee9eb9dd98</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" static="yes">
      <type>static double</type>
      <name>m_PhotoperiodFallMaximumHours</name>
      <anchorfile>classNoctua__Female.html</anchorfile>
      <anchor>a01cd3905ad54e808e1763aad3a45ebad</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" static="yes">
      <type>static double</type>
      <name>m_AestivationTemperatureC</name>
      <anchorfile>classNoctua__Female.html</anchorfile>
      <anchor>ad0607db3f9a23740467a98e0f3321835</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" static="yes">
      <type>static double</type>
      <name>m_AestivationTemperatureSdC</name>
      <anchorfile>classNoctua__Female.html</anchorfile>
      <anchor>abdb506aa75cb10899d4c4cf374b3a238</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" static="yes">
      <type>static int</type>
      <name>m_AestivationWindowDays</name>
      <anchorfile>classNoctua__Female.html</anchorfile>
      <anchor>a41232a8d379d08f5b2512622cf26cf59</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" static="yes">
      <type>static int</type>
      <name>m_LifetimeEggsMinimum</name>
      <anchorfile>classNoctua__Female.html</anchorfile>
      <anchor>a9c5a1d0091efb6e83497d3aea3cd1229</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" static="yes">
      <type>static int</type>
      <name>m_LifetimeEggsMaximum</name>
      <anchorfile>classNoctua__Female.html</anchorfile>
      <anchor>af6142d96cfe54b2c794e40d6786ce3f9</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" static="yes">
      <type>static std::array&lt; double, 2 &gt;</type>
      <name>m_LifetimeEggsBetaShapes</name>
      <anchorfile>classNoctua__Female.html</anchorfile>
      <anchor>aa0b3a1e994edf66c340ace377af179d9</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" static="yes">
      <type>static int</type>
      <name>m_BatchEggsMinimum</name>
      <anchorfile>classNoctua__Female.html</anchorfile>
      <anchor>a0158d8c92b12dfb1d1e31e9f694babf8</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" static="yes">
      <type>static int</type>
      <name>m_BatchEggsMaximum</name>
      <anchorfile>classNoctua__Female.html</anchorfile>
      <anchor>a1768c6d6744ef9462178594a0d83dd1f</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" static="yes">
      <type>static int</type>
      <name>m_SingleBatchBelowEggs</name>
      <anchorfile>classNoctua__Female.html</anchorfile>
      <anchor>a45078ce1d295e0cbd731371b9e2bc01a</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" static="yes">
      <type>static int</type>
      <name>m_BatchesMinimum</name>
      <anchorfile>classNoctua__Female.html</anchorfile>
      <anchor>a53ed002fa01ef32c401cf21bef9b37c7</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" static="yes">
      <type>static int</type>
      <name>m_BatchesMaximum</name>
      <anchorfile>classNoctua__Female.html</anchorfile>
      <anchor>ab665cb2ae564f0695cfd924c2e61c8b5</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" static="yes">
      <type>static double</type>
      <name>m_AestivationRestingFactor</name>
      <anchorfile>classNoctua__Female.html</anchorfile>
      <anchor>a05f5323b041f5de343c6d6f852cba2ef</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" static="yes">
      <type>static double</type>
      <name>m_AestivationCostMaxTemperatureC</name>
      <anchorfile>classNoctua__Female.html</anchorfile>
      <anchor>a51e7e0e241ea2724a82d1ca194f51744</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" static="yes">
      <type>static int</type>
      <name>m_LifespanMinimumDays</name>
      <anchorfile>classNoctua__Female.html</anchorfile>
      <anchor>a296614d6ab7696eda2c6dada0e0aac7e</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" static="yes">
      <type>static double</type>
      <name>m_LifespanMeanDays</name>
      <anchorfile>classNoctua__Female.html</anchorfile>
      <anchor>a17f28beed583a1157847b35bc57a3cc3</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" static="yes">
      <type>static double</type>
      <name>m_LifespanSdDays</name>
      <anchorfile>classNoctua__Female.html</anchorfile>
      <anchor>aefb38ca45b62239d1f13a08150a8ce10</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" static="yes">
      <type>static int</type>
      <name>m_MaturationDelayDays</name>
      <anchorfile>classNoctua__Female.html</anchorfile>
      <anchor>ad6eb38aea45ac607f4f4bdde6e529271</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" static="yes">
      <type>static int</type>
      <name>m_LayingWindowDays</name>
      <anchorfile>classNoctua__Female.html</anchorfile>
      <anchor>af14fa7d522c8bd8db7ecdb24fc416ff8</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" static="yes">
      <type>static double</type>
      <name>m_FlightMinimumTemperature</name>
      <anchorfile>classNoctua__Female.html</anchorfile>
      <anchor>a95b6e2ba82f988d7c1a2d9bb45e542c2</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" static="yes">
      <type>static double</type>
      <name>m_FlightMaximumRain</name>
      <anchorfile>classNoctua__Female.html</anchorfile>
      <anchor>abca065f8c9c18b20af187f76332f4d90</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" static="yes">
      <type>static double</type>
      <name>m_FlightMaximumWind</name>
      <anchorfile>classNoctua__Female.html</anchorfile>
      <anchor>a53e61ea9711f9c46506f6a312d7c0ebf</anchor>
      <arglist></arglist>
    </member>
    <member kind="function" protection="protected">
      <type>TTypeOfPollinatorAdultState</type>
      <name>st_Develop</name>
      <anchorfile>classNoctua__Female.html</anchorfile>
      <anchor>a3479866516ad91679c5797612f6fbdc8</anchor>
      <arglist>() override</arglist>
    </member>
    <member kind="function" protection="protected">
      <type>TTypeOfPollinatorAdultState</type>
      <name>st_Forage</name>
      <anchorfile>classNoctua__Female.html</anchorfile>
      <anchor>ae96e770202fec42c8710f74599ded55a</anchor>
      <arglist>() override</arglist>
    </member>
    <member kind="function" protection="protected">
      <type>TTypeOfPollinatorAdultState</type>
      <name>st_Reproduce</name>
      <anchorfile>classNoctua__Female.html</anchorfile>
      <anchor>abff957164687d81d59f43b96ca859637</anchor>
      <arglist>() override</arglist>
    </member>
    <member kind="function" protection="protected">
      <type>void</type>
      <name>PesticideActiveHoursToday</name>
      <anchorfile>classNoctua__Female.html</anchorfile>
      <anchor>a4bb981e4596204a5e041b2c9ad0dd328</anchor>
      <arglist>(bool a_hours[24]) const override</arglist>
    </member>
    <member kind="function" protection="private">
      <type>bool</type>
      <name>FlyToLayingSite</name>
      <anchorfile>classNoctua__Female.html</anchorfile>
      <anchor>aee3652cb8fbb3e6d6a668b7a9acb11e7</anchor>
      <arglist>()</arglist>
    </member>
    <member kind="function" protection="private">
      <type>bool</type>
      <name>FlyTo</name>
      <anchorfile>classNoctua__Female.html</anchorfile>
      <anchor>adc4a868f9ea5109d50ee5b5988fc6b55</anchor>
      <arglist>(int x, int y)</arglist>
    </member>
    <member kind="function" protection="private">
      <type>Pollinator::FoodPatchTarget</type>
      <name>SelectPatchTarget</name>
      <anchorfile>classNoctua__Female.html</anchorfile>
      <anchor>ad199eaf305aa5e01e6e838c623144a1f</anchor>
      <arglist>()</arglist>
    </member>
    <member kind="function" protection="private">
      <type>double</type>
      <name>RestingPowerAtTodayW</name>
      <anchorfile>classNoctua__Female.html</anchorfile>
      <anchor>a039cb90cba08b77e0afe358815f88449</anchor>
      <arglist>() const</arglist>
    </member>
    <member kind="function" protection="private">
      <type>void</type>
      <name>MoveTo</name>
      <anchorfile>classNoctua__Female.html</anchorfile>
      <anchor>aaf5083b3247dffa1753c1e25e4dcc9ed</anchor>
      <arglist>(int x, int y, double distance_m)</arglist>
    </member>
    <member kind="function" protection="private">
      <type>const Pollinator::PesticideParameters &amp;</type>
      <name>SpeciesPesticideParameters</name>
      <anchorfile>classNoctua__Female.html</anchorfile>
      <anchor>a1de0010f548aead0a9f549320d80531e</anchor>
      <arglist>() const override</arglist>
    </member>
    <member kind="function" protection="private">
      <type>void</type>
      <name>RecordPesticideDeath</name>
      <anchorfile>classNoctua__Female.html</anchorfile>
      <anchor>a65ee7dd79bf5ae76ee486f6dae212e00</anchor>
      <arglist>() override</arglist>
    </member>
    <member kind="variable" protection="private">
      <type>Noctua_Population_Manager *</type>
      <name>m_OurPopulationManager</name>
      <anchorfile>classNoctua__Female.html</anchorfile>
      <anchor>a41f9c079053c28af7e49078d2649094c</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" protection="private">
      <type>double</type>
      <name>m_DistanceRemainingM</name>
      <anchorfile>classNoctua__Female.html</anchorfile>
      <anchor>a166afe5e1e4c9c286f84e672c87a7d33</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" protection="private">
      <type>double</type>
      <name>m_NectarSugarTonightMg</name>
      <anchorfile>classNoctua__Female.html</anchorfile>
      <anchor>ae11d536229386c9e1b9d5a9902e74126</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" protection="private">
      <type>double</type>
      <name>m_NectarSugarTotalMg</name>
      <anchorfile>classNoctua__Female.html</anchorfile>
      <anchor>a4a5528771f4e53b1a9bbf608c3dc21cd</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" protection="private">
      <type>int</type>
      <name>m_MovesTonight</name>
      <anchorfile>classNoctua__Female.html</anchorfile>
      <anchor>a619dc4c7b3cf0f159e91cd0921b4c6fd</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" protection="private">
      <type>bool</type>
      <name>m_AestivatingToday</name>
      <anchorfile>classNoctua__Female.html</anchorfile>
      <anchor>a51adaefc6ab3d0968953df0fd22a8f9f</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" protection="private">
      <type>const double</type>
      <name>m_AestivationThresholdC</name>
      <anchorfile>classNoctua__Female.html</anchorfile>
      <anchor>aa13ebb360ab71fa84899be95727d184c</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" protection="private">
      <type>Noctua::AdultSchedule</type>
      <name>m_Schedule</name>
      <anchorfile>classNoctua__Female.html</anchorfile>
      <anchor>a07a49b9e5b1f2c9136bdc4656ca81254</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" protection="private">
      <type>int</type>
      <name>m_MarkX</name>
      <anchorfile>classNoctua__Female.html</anchorfile>
      <anchor>a2e6ab4d457872e80837b081d5ecb3b73</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" protection="private">
      <type>int</type>
      <name>m_MarkY</name>
      <anchorfile>classNoctua__Female.html</anchorfile>
      <anchor>a36bccd16cdb6d8f6de731e5de7ad21c4</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" protection="private">
      <type>std::array&lt; LightCapture, 40 &gt;</type>
      <name>m_LightCaptures</name>
      <anchorfile>classNoctua__Female.html</anchorfile>
      <anchor>ab5a7801619daa473ab3faa866c05f7c1</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" protection="private">
      <type>int</type>
      <name>m_NextLightCapture</name>
      <anchorfile>classNoctua__Female.html</anchorfile>
      <anchor>a47b52a44c3c58f04412be0c22c9c137b</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" protection="private">
      <type>std::optional&lt; Noctua::ScheduledEggBatch &gt;</type>
      <name>m_TodaysRequest</name>
      <anchorfile>classNoctua__Female.html</anchorfile>
      <anchor>acd48773bf8d4064c29dcaed3f583f907</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" protection="private" static="yes">
      <type>static double</type>
      <name>m_DispersalMinimumM</name>
      <anchorfile>classNoctua__Female.html</anchorfile>
      <anchor>a77bf3390a9be09c84666df369cd47abe</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" protection="private" static="yes">
      <type>static double</type>
      <name>m_DispersalMaximumM</name>
      <anchorfile>classNoctua__Female.html</anchorfile>
      <anchor>a1583df8d9f8e5760793a5546b6797e91</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" protection="private" static="yes">
      <type>static double</type>
      <name>m_DispersalSigmaM</name>
      <anchorfile>classNoctua__Female.html</anchorfile>
      <anchor>abe4e64caea0779a5a53d7afb64bd2bff</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" protection="private" static="yes">
      <type>static double</type>
      <name>m_NectarDailyMaximumMg</name>
      <anchorfile>classNoctua__Female.html</anchorfile>
      <anchor>ae187d09ffe685e4ff58b7d9d48ab89be</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" protection="private" static="yes">
      <type>static Noctua::AdultEnergy</type>
      <name>m_AdultEnergy</name>
      <anchorfile>classNoctua__Female.html</anchorfile>
      <anchor>a02911f6198c0101a55673c91ea985335</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" protection="private" static="yes">
      <type>static Pollinator::EnergyParameters</type>
      <name>m_EnergyParameters</name>
      <anchorfile>classNoctua__Female.html</anchorfile>
      <anchor>ab3be3e03bdc4fb044dd9c2c2ab3d1b61</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" protection="private" static="yes">
      <type>static Pollinator::PatchLeavingParameters</type>
      <name>m_PatchLeaving</name>
      <anchorfile>classNoctua__Female.html</anchorfile>
      <anchor>a9118bad1b198ba9a820aef36b46bcd30</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" protection="private" static="yes">
      <type>static Pollinator::FoodPatchSearchParameters</type>
      <name>m_PatchChoice</name>
      <anchorfile>classNoctua__Female.html</anchorfile>
      <anchor>ac795e74be7eb5d7f8f52318b12c7c913</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" protection="private" static="yes">
      <type>static double</type>
      <name>m_LayingSiteFullAreaM2</name>
      <anchorfile>classNoctua__Female.html</anchorfile>
      <anchor>ad7a48e5866407734070cf5bf41aa495a</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" protection="private" static="yes">
      <type>static Pollinator::PesticideParameters</type>
      <name>m_PesticideParameters</name>
      <anchorfile>classNoctua__Female.html</anchorfile>
      <anchor>a570f84fba67e3c2b494cd30b4539b88f</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" protection="private" static="yes">
      <type>static double</type>
      <name>m_FlowerCompetitionShare</name>
      <anchorfile>classNoctua__Female.html</anchorfile>
      <anchor>a11afc953a36ac597b049453cd1e600a0</anchor>
      <arglist></arglist>
    </member>
  </compound>
  <compound kind="struct">
    <name>Noctua_Female::Allocation</name>
    <filename>structNoctua__Female_1_1Allocation.html</filename>
    <member kind="variable">
      <type>double</type>
      <name>photoperiod_release_fall_h</name>
      <anchorfile>structNoctua__Female_1_1Allocation.html</anchorfile>
      <anchor>a61a4593f403faa32136862eb0102cf93</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>int</type>
      <name>lifespan_days</name>
      <anchorfile>structNoctua__Female_1_1Allocation.html</anchorfile>
      <anchor>a54478174e28766aad677dd242df7e936</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>int</type>
      <name>lifetime_eggs</name>
      <anchorfile>structNoctua__Female_1_1Allocation.html</anchorfile>
      <anchor>a7bf04d08dc08e23188e95a5ad7a4509f</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>std::vector&lt; int &gt;</type>
      <name>batches</name>
      <anchorfile>structNoctua__Female_1_1Allocation.html</anchorfile>
      <anchor>a073e76e2baed6c92cedfbad11d1dcbeb</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>double</type>
      <name>aestivation_temperature_c</name>
      <anchorfile>structNoctua__Female_1_1Allocation.html</anchorfile>
      <anchor>a506b8341fab1110de0137f46c776ce36</anchor>
      <arglist></arglist>
    </member>
  </compound>
  <compound kind="struct">
    <name>Noctua_Female::LightCapture</name>
    <filename>structNoctua__Female_1_1LightCapture.html</filename>
    <member kind="variable">
      <type>int</type>
      <name>day</name>
      <anchorfile>structNoctua__Female_1_1LightCapture.html</anchorfile>
      <anchor>a9959fec40e32aca94daed08082d9aa58</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>int</type>
      <name>x</name>
      <anchorfile>structNoctua__Female_1_1LightCapture.html</anchorfile>
      <anchor>acd71158f7e8c6142529630ec3a8719dd</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>int</type>
      <name>y</name>
      <anchorfile>structNoctua__Female_1_1LightCapture.html</anchorfile>
      <anchor>aa2f0dbb9c4846bf2d93a6e67f82e7f03</anchor>
      <arglist></arglist>
    </member>
  </compound>
  <compound kind="class">
    <name>Noctua_Larva</name>
    <filename>classNoctua__Larva.html</filename>
    <base>Noctua_Base</base>
    <member kind="function">
      <type></type>
      <name>Noctua_Larva</name>
      <anchorfile>classNoctua__Larva.html</anchorfile>
      <anchor>a5c9fca95ccdcb0bf9f830b42a3b1ba10</anchor>
      <arglist>(int x, int y, Landscape *landscape, Noctua_Population_Manager *manager, Noctua::LarvalDevelopmentState development={}, int count=1)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>Step</name>
      <anchorfile>classNoctua__Larva.html</anchorfile>
      <anchor>a58919ba9d70230f35aa7af1074447269</anchor>
      <arglist>() override</arglist>
    </member>
    <member kind="function">
      <type>Noctua::LarvalStage</type>
      <name>Stage</name>
      <anchorfile>classNoctua__Larva.html</anchorfile>
      <anchor>a45abd43ee483d45925f452ba4bd81b20</anchor>
      <arglist>() const</arglist>
    </member>
    <member kind="function">
      <type>double</type>
      <name>DevelopmentProgress</name>
      <anchorfile>classNoctua__Larva.html</anchorfile>
      <anchor>a9173bad2f75a0a933d694c0297e1b72c</anchor>
      <arglist>() const</arglist>
    </member>
    <member kind="function">
      <type>std::uint64_t</type>
      <name>HostId</name>
      <anchorfile>classNoctua__Larva.html</anchorfile>
      <anchor>a1366c4eded179da89d250bfdba3a76f4</anchor>
      <arglist>() const</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>SetHostIds</name>
      <anchorfile>classNoctua__Larva.html</anchorfile>
      <anchor>abf35dca1b5e0a4dab83082848b4267de</anchor>
      <arglist>(std::uint64_t first, int block)</arglist>
    </member>
    <member kind="function">
      <type>int</type>
      <name>Count</name>
      <anchorfile>classNoctua__Larva.html</anchorfile>
      <anchor>a3b5b952a22be4cc33034faeb4dff7f38</anchor>
      <arglist>() const</arglist>
    </member>
    <member kind="function">
      <type>bool</type>
      <name>IsCohort</name>
      <anchorfile>classNoctua__Larva.html</anchorfile>
      <anchor>a9210a9323b39469f011d37301a99927e</anchor>
      <arglist>() const</arglist>
    </member>
    <member kind="function">
      <type>bool</type>
      <name>HasMember</name>
      <anchorfile>classNoctua__Larva.html</anchorfile>
      <anchor>a350b39524152d329e618ecbba77acccb</anchor>
      <arglist>(std::uint64_t id) const</arglist>
    </member>
    <member kind="function">
      <type>std::vector&lt; std::uint64_t &gt;</type>
      <name>MemberIds</name>
      <anchorfile>classNoctua__Larva.html</anchorfile>
      <anchor>a62271dfc45fdcf0c5f7847222fe27f9a</anchor>
      <arglist>() const</arglist>
    </member>
    <member kind="function">
      <type>bool</type>
      <name>RemoveMember</name>
      <anchorfile>classNoctua__Larva.html</anchorfile>
      <anchor>aed436c0e8def6d70fc8118c4c2aa7afd</anchor>
      <arglist>(std::uint64_t id)</arglist>
    </member>
    <member kind="function">
      <type>bool</type>
      <name>OnFarmEvent</name>
      <anchorfile>classNoctua__Larva.html</anchorfile>
      <anchor>ad734548c67aa25794163759084a0eac1</anchor>
      <arglist>(FarmToDo event) override</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>CopyStateTo</name>
      <anchorfile>classNoctua__Larva.html</anchorfile>
      <anchor>aeaf6f2189a2414a6672d020b39454e0b</anchor>
      <arglist>(Noctua_Larva &amp;individual) const</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>SplitIntoIndividuals</name>
      <anchorfile>classNoctua__Larva.html</anchorfile>
      <anchor>a55083bcbe5815cd894b8d664321880e0</anchor>
      <arglist>()</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>ArrestPupation</name>
      <anchorfile>classNoctua__Larva.html</anchorfile>
      <anchor>a737b34e50af18af6d4f897c5cae360da</anchor>
      <arglist>()</arglist>
    </member>
    <member kind="function">
      <type>bool</type>
      <name>PupationArrested</name>
      <anchorfile>classNoctua__Larva.html</anchorfile>
      <anchor>aef5c7a98b26a15f2bf3f2e71460aa137</anchor>
      <arglist>() const</arglist>
    </member>
    <member kind="function">
      <type>double</type>
      <name>OwnReleaseDayLengthHours</name>
      <anchorfile>classNoctua__Larva.html</anchorfile>
      <anchor>a5516a2c0149b56d18ff21862ecffe367</anchor>
      <arglist>() const</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>KillThis</name>
      <anchorfile>classNoctua__Larva.html</anchorfile>
      <anchor>af41a16850db1450f7ca791ebd057c705</anchor>
      <arglist>() override</arglist>
    </member>
    <member kind="function" static="yes">
      <type>static void</type>
      <name>SetParameterValues</name>
      <anchorfile>classNoctua__Larva.html</anchorfile>
      <anchor>aee467cfc2b10fa54c630f18296a9f27e</anchor>
      <arglist>()</arglist>
    </member>
    <member kind="function" static="yes">
      <type>static Noctua::MoistureSurvivalParameters</type>
      <name>MoistureResponse</name>
      <anchorfile>classNoctua__Larva.html</anchorfile>
      <anchor>aaa6df3e8578c0e69f1ef858fe15b18a6</anchor>
      <arglist>(Noctua::LarvalStage stage)</arglist>
    </member>
    <member kind="function" static="yes">
      <type>static double</type>
      <name>LarvalLeafIntakeM2</name>
      <anchorfile>classNoctua__Larva.html</anchorfile>
      <anchor>ac036019cf8ff52007718c61f12a8d818</anchor>
      <arglist>()</arglist>
    </member>
    <member kind="variable" static="yes">
      <type>static Noctua::DensityMortalityParameters</type>
      <name>m_LarvalMortality</name>
      <anchorfile>classNoctua__Larva.html</anchorfile>
      <anchor>a5132ed29cc6f24343160353fef0aceeb</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" static="yes">
      <type>static double</type>
      <name>m_SoilStageBaselineMortality</name>
      <anchorfile>classNoctua__Larva.html</anchorfile>
      <anchor>a526856cca5c3b5dc9ed60024ff7fec77</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" static="yes">
      <type>static bool</type>
      <name>m_CrowdingSizeAsymmetric</name>
      <anchorfile>classNoctua__Larva.html</anchorfile>
      <anchor>a337fdb7b412841a1635a620c1ed9d86b</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" static="yes">
      <type>static double</type>
      <name>m_SoilStageWetEdgeMpa</name>
      <anchorfile>classNoctua__Larva.html</anchorfile>
      <anchor>a1426228c5cf51b471729ec659a17650d</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" static="yes">
      <type>static int</type>
      <name>m_MoistureWetMaxInstar</name>
      <anchorfile>classNoctua__Larva.html</anchorfile>
      <anchor>a7642c7f1154b23e5ed3188bd3fe76abf</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" static="yes">
      <type>static std::optional&lt; Noctua::LarvalColdMortalityParameters &gt;</type>
      <name>m_LarvalCold</name>
      <anchorfile>classNoctua__Larva.html</anchorfile>
      <anchor>a18f59449616858ecd5693db6d8563183</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" static="yes">
      <type>static double</type>
      <name>m_FeedingDevelopmentFraction</name>
      <anchorfile>classNoctua__Larva.html</anchorfile>
      <anchor>a3663e8fe4302ab7ab61bbdc25a352ead</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" static="yes">
      <type>static ThermalPerformanceParameters</type>
      <name>m_DevelopmentCurve</name>
      <anchorfile>classNoctua__Larva.html</anchorfile>
      <anchor>a0260e4c8c8cb3822876999914ce5b82a</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" static="yes">
      <type>static double</type>
      <name>m_DevelopmentCutoffC</name>
      <anchorfile>classNoctua__Larva.html</anchorfile>
      <anchor>afb154a279118bcbec45f306e308a1b0a</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" static="yes">
      <type>static Noctua::ThermalSurvivalParameters</type>
      <name>m_ThermalSurvival</name>
      <anchorfile>classNoctua__Larva.html</anchorfile>
      <anchor>aef3ef931220f117ff30a2efddc141738</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" static="yes">
      <type>static double</type>
      <name>m_PrepupalThresholdC</name>
      <anchorfile>classNoctua__Larva.html</anchorfile>
      <anchor>aad7066f2016c6734a79476c74267da1b</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" static="yes">
      <type>static double</type>
      <name>m_PrepupalReleaseDayLengthH</name>
      <anchorfile>classNoctua__Larva.html</anchorfile>
      <anchor>ac4812ccb63fbb10d52f05158b067ebfb</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" static="yes">
      <type>static double</type>
      <name>m_PrepupalReleaseSdH</name>
      <anchorfile>classNoctua__Larva.html</anchorfile>
      <anchor>a501a4eb53b25c6bd0ec7de664f689495</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" static="yes">
      <type>static Pollinator::ImmaturePesticideParameters</type>
      <name>m_LarvalPesticide</name>
      <anchorfile>classNoctua__Larva.html</anchorfile>
      <anchor>ab0ca0396b49f3349fb363f019f732cc7</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" static="yes">
      <type>static double</type>
      <name>m_LarvalLeafIntakeM2</name>
      <anchorfile>classNoctua__Larva.html</anchorfile>
      <anchor>a7ed04892495e81666210c5e4059bcf92</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" static="yes">
      <type>static int</type>
      <name>m_CohortSplitInstar</name>
      <anchorfile>classNoctua__Larva.html</anchorfile>
      <anchor>af4ca944b5fc68fd696c788acb139eedf</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" static="yes">
      <type>static double</type>
      <name>m_PupationParasitismMaximum</name>
      <anchorfile>classNoctua__Larva.html</anchorfile>
      <anchor>ac42c243a08fb8eb66a5fdcdebab2d2df</anchor>
      <arglist></arglist>
    </member>
    <member kind="function" protection="private">
      <type>double</type>
      <name>DevelopmentRateMultiplier</name>
      <anchorfile>classNoctua__Larva.html</anchorfile>
      <anchor>a5774cfd243c0216955590edf93fbdd42</anchor>
      <arglist>()</arglist>
    </member>
    <member kind="function" protection="private">
      <type>bool</type>
      <name>RemoveDeaths</name>
      <anchorfile>classNoctua__Larva.html</anchorfile>
      <anchor>af03267383f9eb1d630425b70ed2e983b</anchor>
      <arglist>(int deaths)</arglist>
    </member>
    <member kind="function" protection="private">
      <type>int</type>
      <name>Deaths</name>
      <anchorfile>classNoctua__Larva.html</anchorfile>
      <anchor>a6afff512f4cd88ec84ae39d13c888cba</anchor>
      <arglist>(double probability)</arglist>
    </member>
    <member kind="function" protection="private">
      <type>int</type>
      <name>VegetationRemovalDeaths</name>
      <anchorfile>classNoctua__Larva.html</anchorfile>
      <anchor>a9c987a4fa485e8b01122b74522a05b4c</anchor>
      <arglist>()</arglist>
    </member>
    <member kind="function" protection="private">
      <type>int</type>
      <name>DeathsToday</name>
      <anchorfile>classNoctua__Larva.html</anchorfile>
      <anchor>a0555638459b97f203961d1dd954bfe4b</anchor>
      <arglist>()</arglist>
    </member>
    <member kind="function" protection="private">
      <type>NoctuaState</type>
      <name>st_SplitCohort</name>
      <anchorfile>classNoctua__Larva.html</anchorfile>
      <anchor>a07000b8152fe3a4c2b5548e64f76202e</anchor>
      <arglist>()</arglist>
    </member>
    <member kind="function" protection="private">
      <type>int</type>
      <name>PesticideDeaths</name>
      <anchorfile>classNoctua__Larva.html</anchorfile>
      <anchor>a55c2de44718942065a19454d45f6a3ae</anchor>
      <arglist>()</arglist>
    </member>
    <member kind="function" protection="private">
      <type>Noctua::WinterImmatureStage</type>
      <name>WinterStage</name>
      <anchorfile>classNoctua__Larva.html</anchorfile>
      <anchor>a60ce7663e980787340f8113bbee465fd</anchor>
      <arglist>() const override</arglist>
    </member>
    <member kind="function" protection="private">
      <type>NoctuaState</type>
      <name>st_Develop</name>
      <anchorfile>classNoctua__Larva.html</anchorfile>
      <anchor>a36efa819067aa4551c00d43f309a77e4</anchor>
      <arglist>()</arglist>
    </member>
    <member kind="function" protection="private">
      <type>NoctuaState</type>
      <name>st_Dormant</name>
      <anchorfile>classNoctua__Larva.html</anchorfile>
      <anchor>aa4f501f3c58b05e09a7832e57a7482e2</anchor>
      <arglist>()</arglist>
    </member>
    <member kind="function" protection="private">
      <type>NoctuaState</type>
      <name>st_Pupate</name>
      <anchorfile>classNoctua__Larva.html</anchorfile>
      <anchor>a68a69d89e76b2394a654986eeba6e2a6</anchor>
      <arglist>()</arglist>
    </member>
    <member kind="variable" protection="private">
      <type>std::uint64_t</type>
      <name>m_HostId</name>
      <anchorfile>classNoctua__Larva.html</anchorfile>
      <anchor>af486a07eda0be67ee7e22fd46f295731</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" protection="private">
      <type>bool</type>
      <name>m_PupationArrested</name>
      <anchorfile>classNoctua__Larva.html</anchorfile>
      <anchor>af1e2d851d4827fff3cd3b8ade1ac49cb</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" protection="private">
      <type>bool</type>
      <name>m_PrepupalReleased</name>
      <anchorfile>classNoctua__Larva.html</anchorfile>
      <anchor>a3be63c6b8357fe482b2962ff4f9e8390</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" protection="private">
      <type>double</type>
      <name>m_OwnReleaseDayLengthH</name>
      <anchorfile>classNoctua__Larva.html</anchorfile>
      <anchor>aa0ba86fb00a848941bd6fb4adbbc257a</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" protection="private">
      <type>bool</type>
      <name>m_PrepupalReleaseDrawn</name>
      <anchorfile>classNoctua__Larva.html</anchorfile>
      <anchor>a0632c5a194cb094e20e27f6ca8ce3354</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" protection="private">
      <type>bool</type>
      <name>m_EnteredSeventhInstar</name>
      <anchorfile>classNoctua__Larva.html</anchorfile>
      <anchor>ae5d2d50fc0387645528bf3db729b91ba</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" protection="private">
      <type>double</type>
      <name>m_DevelopmentRateMultiplier</name>
      <anchorfile>classNoctua__Larva.html</anchorfile>
      <anchor>a767b4d1a481a28c55e6ce34cdac7faaf</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" protection="private">
      <type>bool</type>
      <name>m_DevelopmentRateDrawn</name>
      <anchorfile>classNoctua__Larva.html</anchorfile>
      <anchor>ad88bf8109110f7377310efb987632467</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" protection="private">
      <type>int</type>
      <name>m_Count</name>
      <anchorfile>classNoctua__Larva.html</anchorfile>
      <anchor>a757b26bc9c25deedade2a42c99c61bf7</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" protection="private">
      <type>std::vector&lt; bool &gt;</type>
      <name>m_Members</name>
      <anchorfile>classNoctua__Larva.html</anchorfile>
      <anchor>a1099862681b9b234584c74cb0e878ba3</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" protection="private">
      <type>Noctua::LarvalDevelopmentState</type>
      <name>m_Development</name>
      <anchorfile>classNoctua__Larva.html</anchorfile>
      <anchor>a50474fc22966f0bed958a9a2f195c417</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" protection="private">
      <type>double</type>
      <name>m_SurplusDayFraction</name>
      <anchorfile>classNoctua__Larva.html</anchorfile>
      <anchor>a4ac46291a7d1c57230ad60a4b17f722d</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" protection="private" static="yes">
      <type>static double</type>
      <name>m_VegetationRemovalMortality</name>
      <anchorfile>classNoctua__Larva.html</anchorfile>
      <anchor>a4daac865cc83830536e0407257403681</anchor>
      <arglist></arglist>
    </member>
  </compound>
  <compound kind="class">
    <name>Noctua_Population_Manager</name>
    <filename>classNoctua__Population__Manager.html</filename>
    <class kind="struct">Noctua_Population_Manager::LayingSite</class>
    <class kind="struct">Noctua_Population_Manager::HostView</class>
    <class kind="struct">Noctua_Population_Manager::SurfaceCensusEntry</class>
    <class kind="struct">Noctua_Population_Manager::SurfaceCensusRecord</class>
    <member kind="function">
      <type></type>
      <name>Noctua_Population_Manager</name>
      <anchorfile>classNoctua__Population__Manager.html</anchorfile>
      <anchor>a4b5f58a204016ce8f70925681cf714dd</anchor>
      <arglist>(Landscape *landscape)</arglist>
    </member>
    <member kind="function">
      <type></type>
      <name>~Noctua_Population_Manager</name>
      <anchorfile>classNoctua__Population__Manager.html</anchorfile>
      <anchor>a05849f17677775b6e589aad2b0911f41</anchor>
      <arglist>() override=default</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>Run</name>
      <anchorfile>classNoctua__Population__Manager.html</anchorfile>
      <anchor>acc2015f64051bfb9cc3dd8155fbbb10e</anchor>
      <arglist>(int steps) override</arglist>
    </member>
    <member kind="function">
      <type>TAnimal *</type>
      <name>CreateObjects</name>
      <anchorfile>classNoctua__Population__Manager.html</anchorfile>
      <anchor>aa653bb656985854b2c47144bda086b00</anchor>
      <arglist>(NoctuaLifeStage stage, const struct_Noctua &amp;data, int number=1)</arglist>
    </member>
    <member kind="function">
      <type>Noctua_EggBatch *</type>
      <name>CreateEgg</name>
      <anchorfile>classNoctua__Population__Manager.html</anchorfile>
      <anchor>a19cd2b32af0e6dc6e1ab5e4fd1844a87</anchor>
      <arglist>(int x, int y, double progress=0.0, int eggs=1)</arglist>
    </member>
    <member kind="function">
      <type>Noctua_Larva *</type>
      <name>CreateLarva</name>
      <anchorfile>classNoctua__Population__Manager.html</anchorfile>
      <anchor>adef5f8bf0d72df5c22d3a6a2ca637603</anchor>
      <arglist>(int x, int y, Noctua::LarvalDevelopmentState state={}, int count=1)</arglist>
    </member>
    <member kind="function">
      <type>Noctua_Larva *</type>
      <name>CreateIndividualFromCohort</name>
      <anchorfile>classNoctua__Population__Manager.html</anchorfile>
      <anchor>ab180390b3c14f6b526d93ad787d45d37</anchor>
      <arglist>(Noctua_Larva &amp;cohort, std::uint64_t id)</arglist>
    </member>
    <member kind="function">
      <type>Noctua_Pupa *</type>
      <name>CreatePupa</name>
      <anchorfile>classNoctua__Population__Manager.html</anchorfile>
      <anchor>a1287acbd82b139bf498b8574faec5339</anchor>
      <arglist>(int x, int y, double progress=0.0)</arglist>
    </member>
    <member kind="function">
      <type>Noctua_Female *</type>
      <name>CreateFemale</name>
      <anchorfile>classNoctua__Population__Manager.html</anchorfile>
      <anchor>a73ab300029ad7930109e4f9249c1f8b9</anchor>
      <arglist>(int x, int y)</arglist>
    </member>
    <member kind="function">
      <type>int</type>
      <name>CreateEggClutch</name>
      <anchorfile>classNoctua__Population__Manager.html</anchorfile>
      <anchor>a0e09e634777cf70dca035880e672a8c5</anchor>
      <arglist>(int x, int y, int count)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>SeedFounders</name>
      <anchorfile>classNoctua__Population__Manager.html</anchorfile>
      <anchor>a70c99e40d2fc453fd5c3503be746ebc6</anchor>
      <arglist>()</arglist>
    </member>
    <member kind="function">
      <type>double</type>
      <name>DailyTemperature</name>
      <anchorfile>classNoctua__Population__Manager.html</anchorfile>
      <anchor>a0faea69d33e90ff6dfad557abbafa697</anchor>
      <arglist>() const</arglist>
    </member>
    <member kind="function">
      <type>Noctua_Larva *</type>
      <name>HatchLarvae</name>
      <anchorfile>classNoctua__Population__Manager.html</anchorfile>
      <anchor>af9f26927008ab0283d05a7a74c41b704</anchor>
      <arglist>(int x, int y, int count, double carried=0.0)</arglist>
    </member>
    <member kind="function">
      <type>Noctua_Pupa *</type>
      <name>Pupate</name>
      <anchorfile>classNoctua__Population__Manager.html</anchorfile>
      <anchor>a16f855f3925552526d577bef85994464</anchor>
      <arglist>(int x, int y, double carried=0.0)</arglist>
    </member>
    <member kind="function">
      <type>Noctua_Female *</type>
      <name>EmergeAdult</name>
      <anchorfile>classNoctua__Population__Manager.html</anchorfile>
      <anchor>a606fce25b011573fd5799e592efc5741</anchor>
      <arglist>(int x, int y, bool female)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>LayClutch</name>
      <anchorfile>classNoctua__Population__Manager.html</anchorfile>
      <anchor>a080f5f8c1750cbc1c131b738a0b94f54</anchor>
      <arglist>(const Noctua_Female &amp;female, int eggs)</arglist>
    </member>
    <member kind="function">
      <type>bool</type>
      <name>NightFlightPossible</name>
      <anchorfile>classNoctua__Population__Manager.html</anchorfile>
      <anchor>a51c1bbaa419e359d6375401f5d33e883</anchor>
      <arglist>() const</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>NightFlightHours</name>
      <anchorfile>classNoctua__Population__Manager.html</anchorfile>
      <anchor>a20c6d44defc1d2eeea4c25198e034778</anchor>
      <arglist>(bool a_hours[24]) const</arglist>
    </member>
    <member kind="function">
      <type>int</type>
      <name>NightFlightHourCount</name>
      <anchorfile>classNoctua__Population__Manager.html</anchorfile>
      <anchor>ad66f60dc5b8e952127474a51b8bcbd32</anchor>
      <arglist>() const</arglist>
    </member>
    <member kind="function">
      <type>double</type>
      <name>SoilSuctionAt</name>
      <anchorfile>classNoctua__Population__Manager.html</anchorfile>
      <anchor>a9051962986070d6714d041a8458307ed</anchor>
      <arglist>(int x, int y) const</arglist>
    </member>
    <member kind="function">
      <type>double</type>
      <name>MinimumTemperature</name>
      <anchorfile>classNoctua__Population__Manager.html</anchorfile>
      <anchor>a93d711e77ba7271de39d335e31254ce2</anchor>
      <arglist>() const</arglist>
    </member>
    <member kind="function">
      <type>double</type>
      <name>WeeklyMeanTemperature</name>
      <anchorfile>classNoctua__Population__Manager.html</anchorfile>
      <anchor>a1ca706bf340ea072792fa7716e110df4</anchor>
      <arglist>() const</arglist>
    </member>
    <member kind="function">
      <type>double</type>
      <name>DayLengthFallHours</name>
      <anchorfile>classNoctua__Population__Manager.html</anchorfile>
      <anchor>a99642180021adf5fe290dc41b1807c83</anchor>
      <arglist>() const</arglist>
    </member>
    <member kind="function">
      <type>double</type>
      <name>DayLengthHours</name>
      <anchorfile>classNoctua__Population__Manager.html</anchorfile>
      <anchor>ac20aa9431c9ea9bd89b9122e49ab3a24</anchor>
      <arglist>() const</arglist>
    </member>
    <member kind="function">
      <type>double</type>
      <name>LongestDayLengthHours</name>
      <anchorfile>classNoctua__Population__Manager.html</anchorfile>
      <anchor>a6459d5cc49e226c7c6592199c4865a96</anchor>
      <arglist>() const</arglist>
    </member>
    <member kind="function">
      <type>double</type>
      <name>PupationParasitismToday</name>
      <anchorfile>classNoctua__Population__Manager.html</anchorfile>
      <anchor>a5e93c32ea3af41e8c30d281d5a2073cf</anchor>
      <arglist>() const</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>RecordPupationParasitism</name>
      <anchorfile>classNoctua__Population__Manager.html</anchorfile>
      <anchor>a5f43f43392535deb17e9a307f452e78d</anchor>
      <arglist>()</arglist>
    </member>
    <member kind="function">
      <type>std::uint64_t</type>
      <name>PupationParasitismDeaths</name>
      <anchorfile>classNoctua__Population__Manager.html</anchorfile>
      <anchor>a8d7caadafddee64697753091c6eabc3e</anchor>
      <arglist>() const</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>RecordSeventhInstarEntries</name>
      <anchorfile>classNoctua__Population__Manager.html</anchorfile>
      <anchor>a704ef302fdaddf82a8789746e43c309c</anchor>
      <arglist>(int members)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>RecordSeventhInstarAdult</name>
      <anchorfile>classNoctua__Population__Manager.html</anchorfile>
      <anchor>a1937e9292652a83506617a61298bf559</anchor>
      <arglist>()</arglist>
    </member>
    <member kind="function">
      <type>std::uint64_t</type>
      <name>SeventhInstarAdults</name>
      <anchorfile>classNoctua__Population__Manager.html</anchorfile>
      <anchor>af15ecd14afb1007c91fc3a647a566be7</anchor>
      <arglist>() const</arglist>
    </member>
    <member kind="function">
      <type>double</type>
      <name>OutbreakAreaThisYearM2</name>
      <anchorfile>classNoctua__Population__Manager.html</anchorfile>
      <anchor>a848dbc301149ea108743a2d7fcc53ba0</anchor>
      <arglist>() const</arglist>
    </member>
    <member kind="function">
      <type>double</type>
      <name>OutbreakAreaInstar3PlusThisYearM2</name>
      <anchorfile>classNoctua__Population__Manager.html</anchorfile>
      <anchor>a2dea85aa12eafaef2b94ce57e8529ab2</anchor>
      <arglist>() const</arglist>
    </member>
    <member kind="function">
      <type>double</type>
      <name>MaxPolygonInstar3PlusDensityM2</name>
      <anchorfile>classNoctua__Population__Manager.html</anchorfile>
      <anchor>a1f49911433600d5d6e8f50f95967a56e</anchor>
      <arglist>() const</arglist>
    </member>
    <member kind="function">
      <type>Noctua::PatchNectar</type>
      <name>CurrentPatchNectar</name>
      <anchorfile>classNoctua__Population__Manager.html</anchorfile>
      <anchor>a1eba9e051d2e4b52f039a638e18b27bb</anchor>
      <arglist>(int x, int y) const</arglist>
    </member>
    <member kind="function">
      <type>double</type>
      <name>TakeNectarSugar</name>
      <anchorfile>classNoctua__Population__Manager.html</anchorfile>
      <anchor>a675c77c8b3d9f97b7617295ed60fa062</anchor>
      <arglist>(int x, int y, double sugarMg)</arglist>
    </member>
    <member kind="function">
      <type>std::vector&lt; Pollinator::FoodPatchCandidate &gt;</type>
      <name>NectarPatchesInRange</name>
      <anchorfile>classNoctua__Population__Manager.html</anchorfile>
      <anchor>a080ba00ffd9f17d48cecd14da536b261</anchor>
      <arglist>(int x, int y, double maximumDistance) const</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>RecordStarvation</name>
      <anchorfile>classNoctua__Population__Manager.html</anchorfile>
      <anchor>a4bfc1f95a71a339c6a8234e59735cc2f</anchor>
      <arglist>()</arglist>
    </member>
    <member kind="function">
      <type>std::uint64_t</type>
      <name>StarvationDeaths</name>
      <anchorfile>classNoctua__Population__Manager.html</anchorfile>
      <anchor>aeba5bb5679dc90abb47d9f0ea1c039dd</anchor>
      <arglist>() const</arglist>
    </member>
    <member kind="function">
      <type>std::vector&lt; LayingSite &gt;</type>
      <name>LayingSitesWithin</name>
      <anchorfile>classNoctua__Population__Manager.html</anchorfile>
      <anchor>a19a5b8f967865ae1bad46a0fe30d769f</anchor>
      <arglist>(int x, int y, double range_m) const</arglist>
    </member>
    <member kind="function">
      <type>bool</type>
      <name>VegetationRemovedToday</name>
      <anchorfile>classNoctua__Population__Manager.html</anchorfile>
      <anchor>aa828a1b7d45ecb3a5fbfb435143eacb8</anchor>
      <arglist>(int x, int y) const</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>RecordLayingRefusal</name>
      <anchorfile>classNoctua__Population__Manager.html</anchorfile>
      <anchor>a622cbe2a5ec5c849077b4ce0b25d2c58</anchor>
      <arglist>()</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>RecordYoungLarvalMoistureLoss</name>
      <anchorfile>classNoctua__Population__Manager.html</anchorfile>
      <anchor>af7403a8b96cff0e8a99661fc37dcd493</anchor>
      <arglist>(double expected_losses, bool wet)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>RecordPesticideDeath</name>
      <anchorfile>classNoctua__Population__Manager.html</anchorfile>
      <anchor>a0bd7e9c982a22f6b2ef497d4412d56ba</anchor>
      <arglist>(NoctuaLifeStage stage, int deaths=1)</arglist>
    </member>
    <member kind="function">
      <type>std::optional&lt; HostView &gt;</type>
      <name>FindHost</name>
      <anchorfile>classNoctua__Population__Manager.html</anchorfile>
      <anchor>accd7c0a34a6361db0d4087428063d712</anchor>
      <arglist>(std::uint64_t id) const</arglist>
    </member>
    <member kind="function">
      <type>std::vector&lt; HostView &gt;</type>
      <name>HostSnapshot</name>
      <anchorfile>classNoctua__Population__Manager.html</anchorfile>
      <anchor>aaec240f5bad35cf2e61500936630707c</anchor>
      <arglist>() const</arglist>
    </member>
    <member kind="function">
      <type>bool</type>
      <name>KillHostExternally</name>
      <anchorfile>classNoctua__Population__Manager.html</anchorfile>
      <anchor>a279fb68d99f4e66f3e745ca390342d46</anchor>
      <arglist>(std::uint64_t id)</arglist>
    </member>
    <member kind="function">
      <type>bool</type>
      <name>ArrestHostPupation</name>
      <anchorfile>classNoctua__Population__Manager.html</anchorfile>
      <anchor>a288db47b418a735bbedfe502ea582c08</anchor>
      <arglist>(std::uint64_t id)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>SetExternalDevelopmentMultiplier</name>
      <anchorfile>classNoctua__Population__Manager.html</anchorfile>
      <anchor>aab1d890a0e15e33103292b3fa28e3938</anchor>
      <arglist>(std::uint64_t id, int effective_day, double multiplier)</arglist>
    </member>
    <member kind="function">
      <type>double</type>
      <name>ExternalDevelopmentMultiplier</name>
      <anchorfile>classNoctua__Population__Manager.html</anchorfile>
      <anchor>a2038a0234191e9d3e8155c46f0e797ef</anchor>
      <arglist>(std::uint64_t id) const</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>ForgetHost</name>
      <anchorfile>classNoctua__Population__Manager.html</anchorfile>
      <anchor>af022effaceedc67f69eff5b4a2786bff</anchor>
      <arglist>(std::uint64_t id)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>ForgetCohort</name>
      <anchorfile>classNoctua__Population__Manager.html</anchorfile>
      <anchor>a777bc2b384c349352f405ed2296e603d</anchor>
      <arglist>(std::uint64_t first_id)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>RequestCohortSplit</name>
      <anchorfile>classNoctua__Population__Manager.html</anchorfile>
      <anchor>a615df106754cf726ea99e494537464a0</anchor>
      <arglist>(Noctua_Larva &amp;cohort)</arglist>
    </member>
    <member kind="function">
      <type>Noctua_Larva *</type>
      <name>IndividualiseHost</name>
      <anchorfile>classNoctua__Population__Manager.html</anchorfile>
      <anchor>a484d9c44f7c5c34082cf446c9e670754</anchor>
      <arglist>(std::uint64_t id)</arglist>
    </member>
    <member kind="function">
      <type>double</type>
      <name>LarvalDensityPer100SquareMetresAt</name>
      <anchorfile>classNoctua__Population__Manager.html</anchorfile>
      <anchor>ae3aa342e68fbbd33fa919aa3ee0dda6a</anchor>
      <arglist>(int x, int y) const</arglist>
    </member>
    <member kind="function">
      <type>std::uint64_t</type>
      <name>LarvaeInPolygonAt</name>
      <anchorfile>classNoctua__Population__Manager.html</anchorfile>
      <anchor>aa8604d18d0e618c075567639c4b5e802</anchor>
      <arglist>(int x, int y) const</arglist>
    </member>
    <member kind="function">
      <type>double</type>
      <name>SurfaceLarvalDensityAtLeastAsDevelopedPer100SquareMetresAt</name>
      <anchorfile>classNoctua__Population__Manager.html</anchorfile>
      <anchor>a7d6186aac9a4ec2436788ceb89f9c024</anchor>
      <arglist>(int x, int y, double progress) const</arglist>
    </member>
    <member kind="function">
      <type>std::vector&lt; FarmToDo &gt;</type>
      <name>FarmTreatmentsAt</name>
      <anchorfile>classNoctua__Population__Manager.html</anchorfile>
      <anchor>a3e4af1d2eff461f21ce1f8790f6abb77</anchor>
      <arglist>(int x, int y) const</arglist>
    </member>
    <member kind="function">
      <type>std::uint64_t</type>
      <name>LiveEggs</name>
      <anchorfile>classNoctua__Population__Manager.html</anchorfile>
      <anchor>af9b0e62a06877d8e47cbdf5668e82f29</anchor>
      <arglist>()</arglist>
    </member>
    <member kind="function">
      <type>std::uint64_t</type>
      <name>LiveLarvae</name>
      <anchorfile>classNoctua__Population__Manager.html</anchorfile>
      <anchor>a4845a199b30a7e94974c43e2f4ac63dd</anchor>
      <arglist>()</arglist>
    </member>
    <member kind="function">
      <type>std::uint64_t</type>
      <name>EggsLaid</name>
      <anchorfile>classNoctua__Population__Manager.html</anchorfile>
      <anchor>aeecb4d967433ef8adff19e4af8f480c3</anchor>
      <arglist>() const</arglist>
    </member>
    <member kind="function">
      <type>std::uint64_t</type>
      <name>HatchEvents</name>
      <anchorfile>classNoctua__Population__Manager.html</anchorfile>
      <anchor>a90107a0bd635c732320903a2f2033a13</anchor>
      <arglist>() const</arglist>
    </member>
    <member kind="function">
      <type>std::uint64_t</type>
      <name>PupationEvents</name>
      <anchorfile>classNoctua__Population__Manager.html</anchorfile>
      <anchor>ac75426093128fe91a4257b83c0d218d9</anchor>
      <arglist>() const</arglist>
    </member>
    <member kind="function">
      <type>std::uint64_t</type>
      <name>FemaleEmergences</name>
      <anchorfile>classNoctua__Population__Manager.html</anchorfile>
      <anchor>a6bace48d6822528f11267d197496517e</anchor>
      <arglist>() const</arglist>
    </member>
    <member kind="function">
      <type>std::uint64_t</type>
      <name>MaleEmergences</name>
      <anchorfile>classNoctua__Population__Manager.html</anchorfile>
      <anchor>a556b0ddb69981492df33a10e7101d3bc</anchor>
      <arglist>() const</arglist>
    </member>
    <member kind="function">
      <type>std::uint64_t</type>
      <name>LayingRefusals</name>
      <anchorfile>classNoctua__Population__Manager.html</anchorfile>
      <anchor>a51b9ec4358698e501d8345e70c011c5b</anchor>
      <arglist>() const</arglist>
    </member>
    <member kind="function">
      <type>std::uint64_t</type>
      <name>LarvalPesticideDeaths</name>
      <anchorfile>classNoctua__Population__Manager.html</anchorfile>
      <anchor>a77807a8ea3555f89a78ee6250644c219</anchor>
      <arglist>() const</arglist>
    </member>
    <member kind="function">
      <type>std::uint64_t</type>
      <name>FemalePesticideDeaths</name>
      <anchorfile>classNoctua__Population__Manager.html</anchorfile>
      <anchor>a11982373832e184ea769c68af9954437</anchor>
      <arglist>() const</arglist>
    </member>
    <member kind="function">
      <type>std::uint64_t</type>
      <name>EggPesticideDeaths</name>
      <anchorfile>classNoctua__Population__Manager.html</anchorfile>
      <anchor>a9992cd633158f743f4962e956a36eb9d</anchor>
      <arglist>() const</arglist>
    </member>
    <member kind="function">
      <type>std::uint64_t</type>
      <name>PupalPesticideDeaths</name>
      <anchorfile>classNoctua__Population__Manager.html</anchorfile>
      <anchor>a88d04bb540a28a77bd8171ab8a1d0bc4</anchor>
      <arglist>() const</arglist>
    </member>
    <member kind="function">
      <type>std::uint64_t</type>
      <name>FirstLayingEvents</name>
      <anchorfile>classNoctua__Population__Manager.html</anchorfile>
      <anchor>a8bf5ea8bc216f55390e0facbca9af6b2</anchor>
      <arglist>() const</arglist>
    </member>
    <member kind="function">
      <type>std::uint64_t</type>
      <name>FirstBatchEggs</name>
      <anchorfile>classNoctua__Population__Manager.html</anchorfile>
      <anchor>aa8bb58eb4802e7e0f1017b09c3787188</anchor>
      <arglist>() const</arglist>
    </member>
    <member kind="function">
      <type>std::uint64_t</type>
      <name>LaterLayingEvents</name>
      <anchorfile>classNoctua__Population__Manager.html</anchorfile>
      <anchor>a8be9e989fb91777dc853319afa19ed3a</anchor>
      <arglist>() const</arglist>
    </member>
    <member kind="function">
      <type>unsigned</type>
      <name>CompletedDays</name>
      <anchorfile>classNoctua__Population__Manager.html</anchorfile>
      <anchor>aff9d72286a90b4b78b0c301d74c48a85</anchor>
      <arglist>() const</arglist>
    </member>
    <member kind="function" static="yes">
      <type>static void</type>
      <name>SetParameterValues</name>
      <anchorfile>classNoctua__Population__Manager.html</anchorfile>
      <anchor>ad6ab34b3faa6766340adf6ae578b77be</anchor>
      <arglist>()</arglist>
    </member>
    <member kind="function" protection="protected">
      <type>void</type>
      <name>DoFirst</name>
      <anchorfile>classNoctua__Population__Manager.html</anchorfile>
      <anchor>aa34b3dce174b538ccec23a87866544b9</anchor>
      <arglist>() override</arglist>
    </member>
    <member kind="function" protection="protected">
      <type>void</type>
      <name>DoLast</name>
      <anchorfile>classNoctua__Population__Manager.html</anchorfile>
      <anchor>a3b983f2009cb72108c445aa6cef45cda</anchor>
      <arglist>() override</arglist>
    </member>
    <member kind="function" protection="private">
      <type>void</type>
      <name>ValidatePosition</name>
      <anchorfile>classNoctua__Population__Manager.html</anchorfile>
      <anchor>aea39b497d5e80baa2bb182b81151879f</anchor>
      <arglist>(int x, int y) const</arglist>
    </member>
    <member kind="function" protection="private">
      <type>void</type>
      <name>RebuildLarvalDensity</name>
      <anchorfile>classNoctua__Population__Manager.html</anchorfile>
      <anchor>aaa16644a97cc12e90f138f470f0c8a99</anchor>
      <arglist>()</arglist>
    </member>
    <member kind="function" protection="private">
      <type>void</type>
      <name>BuildSurfaceCensusByDevelopment</name>
      <anchorfile>classNoctua__Population__Manager.html</anchorfile>
      <anchor>ac2d93ea0bcbc73cc0b9fde4076a12716</anchor>
      <arglist>()</arglist>
    </member>
    <member kind="function" protection="private">
      <type>double</type>
      <name>NocturnalActivityFraction</name>
      <anchorfile>classNoctua__Population__Manager.html</anchorfile>
      <anchor>abf117989f0171a89f333662d79002b1c</anchor>
      <arglist>() const</arglist>
    </member>
    <member kind="function" protection="private">
      <type>void</type>
      <name>NightFlightInputs</name>
      <anchorfile>classNoctua__Population__Manager.html</anchorfile>
      <anchor>ab896c6fee3b990ffd7a531968559079c</anchor>
      <arglist>(std::array&lt; ActivityEligibility::HourlyWeather, 24 &gt; &amp;weather, ActivityEligibility::Thresholds &amp;thresholds) const</arglist>
    </member>
    <member kind="function" protection="private">
      <type>void</type>
      <name>WritePhenology</name>
      <anchorfile>classNoctua__Population__Manager.html</anchorfile>
      <anchor>a9a15db00406762e99b7cf6cc85c718d3</anchor>
      <arglist>()</arglist>
    </member>
    <member kind="function" protection="private">
      <type>Noctua_Larva *</type>
      <name>FindLarva</name>
      <anchorfile>classNoctua__Population__Manager.html</anchorfile>
      <anchor>a6d163924e2a69f04c334aa7a411eb64e</anchor>
      <arglist>(std::uint64_t id) const</arglist>
    </member>
    <member kind="function" protection="private">
      <type>void</type>
      <name>TallyCensusOutputs</name>
      <anchorfile>classNoctua__Population__Manager.html</anchorfile>
      <anchor>ab8bc80bda0935b08c9c7f23c66890731</anchor>
      <arglist>()</arglist>
    </member>
    <member kind="variable" protection="private">
      <type>std::vector&lt; std::uint64_t &gt;</type>
      <name>m_LarvaePerPolygon</name>
      <anchorfile>classNoctua__Population__Manager.html</anchorfile>
      <anchor>a40fcd49d4e5824781efcfd77dfb18b51</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" protection="private">
      <type>bool</type>
      <name>m_HasLarvalDensitySnapshot</name>
      <anchorfile>classNoctua__Population__Manager.html</anchorfile>
      <anchor>a7132d87a44c7b554032f6a3e64cd1563</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" protection="private">
      <type>std::vector&lt; SurfaceCensusEntry &gt;</type>
      <name>m_SurfaceCensus</name>
      <anchorfile>classNoctua__Population__Manager.html</anchorfile>
      <anchor>aa32513ec1526b5e4ee0624e8249cf8b5</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" protection="private">
      <type>std::vector&lt; std::size_t &gt;</type>
      <name>m_SurfaceCensusStart</name>
      <anchorfile>classNoctua__Population__Manager.html</anchorfile>
      <anchor>a55acc2e80705b265bc4776b1f1ad4ab0</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" protection="private">
      <type>std::vector&lt; SurfaceCensusRecord &gt;</type>
      <name>m_SurfaceCensusRecords</name>
      <anchorfile>classNoctua__Population__Manager.html</anchorfile>
      <anchor>af35fe5481e61245893b4c57e15e56d54</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" protection="private">
      <type>double</type>
      <name>m_DailyTemperature</name>
      <anchorfile>classNoctua__Population__Manager.html</anchorfile>
      <anchor>a1cb815985bbc76141e67454662e9d04f</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" protection="private">
      <type>double</type>
      <name>m_MinimumTemperature</name>
      <anchorfile>classNoctua__Population__Manager.html</anchorfile>
      <anchor>a4abe17d0a33f0d3be460bcdf59d5713b</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" protection="private">
      <type>double</type>
      <name>m_WeeklyMeanTemperature</name>
      <anchorfile>classNoctua__Population__Manager.html</anchorfile>
      <anchor>ab055eb0c6c80f091b6b58480774a518c</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" protection="private">
      <type>double</type>
      <name>m_DayLengthFallHours</name>
      <anchorfile>classNoctua__Population__Manager.html</anchorfile>
      <anchor>a95abb58973ce45756663030801173e0a</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" protection="private">
      <type>double</type>
      <name>m_DayLengthHours</name>
      <anchorfile>classNoctua__Population__Manager.html</anchorfile>
      <anchor>ab65e7f4d5d3546f4eef8c89884f22227</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" protection="private">
      <type>int</type>
      <name>m_LongestDayInYear</name>
      <anchorfile>classNoctua__Population__Manager.html</anchorfile>
      <anchor>a4a4fb9b270505e8b376f09ef59831696</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" protection="private">
      <type>int</type>
      <name>m_LongestDayLengthMinutes</name>
      <anchorfile>classNoctua__Population__Manager.html</anchorfile>
      <anchor>a819d9119775e011b9942b979befe3630</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" protection="private">
      <type>double</type>
      <name>m_PupationParasitismThisYear</name>
      <anchorfile>classNoctua__Population__Manager.html</anchorfile>
      <anchor>ad2925acf9deb1b42d1f3f2782abe8f41</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" protection="private">
      <type>int</type>
      <name>m_PupationParasitismYear</name>
      <anchorfile>classNoctua__Population__Manager.html</anchorfile>
      <anchor>a5f9a6319347cb57f1d8e7c995989d969</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" protection="private">
      <type>bool</type>
      <name>m_NightFlightPossible</name>
      <anchorfile>classNoctua__Population__Manager.html</anchorfile>
      <anchor>aa599d41d4fbff6cb87a1ce6ecaac31be</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" protection="private">
      <type>double</type>
      <name>m_NightActivityFraction</name>
      <anchorfile>classNoctua__Population__Manager.html</anchorfile>
      <anchor>adbe92d1225945133dd7dc7d90fafc094</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" protection="private">
      <type>int</type>
      <name>m_NightFlightHourCount</name>
      <anchorfile>classNoctua__Population__Manager.html</anchorfile>
      <anchor>aa6fc5b18bc1cfbc17e4728b54c230188</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" protection="private">
      <type>std::vector&lt; LayingSite &gt;</type>
      <name>m_LayingSites</name>
      <anchorfile>classNoctua__Population__Manager.html</anchorfile>
      <anchor>ac338e1db9777fd9837faf4bd88f01110</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" protection="private">
      <type>Pollinator::FlowerPatchSupply</type>
      <name>m_FlowerPatches</name>
      <anchorfile>classNoctua__Population__Manager.html</anchorfile>
      <anchor>af62183dceb32bac72873ba21d14f234b</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" protection="private">
      <type>std::uint64_t</type>
      <name>m_NextHostId</name>
      <anchorfile>classNoctua__Population__Manager.html</anchorfile>
      <anchor>a96fc9328c3ad1bbfb9f7e2fe1c26c087</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" protection="private">
      <type>std::map&lt; std::uint64_t, Noctua_Larva * &gt;</type>
      <name>m_Hosts</name>
      <anchorfile>classNoctua__Population__Manager.html</anchorfile>
      <anchor>a01205d704bd6a0826f56eebf5a325c9f</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" protection="private">
      <type>std::map&lt; std::uint64_t, Noctua_Larva * &gt;</type>
      <name>m_Cohorts</name>
      <anchorfile>classNoctua__Population__Manager.html</anchorfile>
      <anchor>af230329f4760c439796671e0a1a652d4</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" protection="private">
      <type>std::vector&lt; Noctua_Larva * &gt;</type>
      <name>m_CohortsToSplit</name>
      <anchorfile>classNoctua__Population__Manager.html</anchorfile>
      <anchor>a9f0eba948ae11ad540fce1b22e5a6378</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" protection="private">
      <type>std::unordered_map&lt; std::uint64_t, std::pair&lt; int, double &gt; &gt;</type>
      <name>m_ExternalDevelopmentMultipliers</name>
      <anchorfile>classNoctua__Population__Manager.html</anchorfile>
      <anchor>a5a6226f872bdc6a648cf748a27107929</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" protection="private">
      <type>unsigned</type>
      <name>m_CompletedDays</name>
      <anchorfile>classNoctua__Population__Manager.html</anchorfile>
      <anchor>ac409fa861b24b2982c39a650fc5c745b</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" protection="private">
      <type>std::uint64_t</type>
      <name>m_EggsLaid</name>
      <anchorfile>classNoctua__Population__Manager.html</anchorfile>
      <anchor>ae7950ca27c7257e4c70b961609d002e2</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" protection="private">
      <type>std::uint64_t</type>
      <name>m_HatchEvents</name>
      <anchorfile>classNoctua__Population__Manager.html</anchorfile>
      <anchor>ad5d525000d65f9ecfe2779dd3634d903</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" protection="private">
      <type>std::uint64_t</type>
      <name>m_PupationEvents</name>
      <anchorfile>classNoctua__Population__Manager.html</anchorfile>
      <anchor>ab5620524897985e220312c7acd902720</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" protection="private">
      <type>std::uint64_t</type>
      <name>m_FemaleEmergences</name>
      <anchorfile>classNoctua__Population__Manager.html</anchorfile>
      <anchor>abfd2d405032877452bc97551ba6b423a</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" protection="private">
      <type>std::uint64_t</type>
      <name>m_MaleEmergences</name>
      <anchorfile>classNoctua__Population__Manager.html</anchorfile>
      <anchor>adf18c9453a9111175988306e6d163371</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" protection="private">
      <type>std::uint64_t</type>
      <name>m_LayingRefusals</name>
      <anchorfile>classNoctua__Population__Manager.html</anchorfile>
      <anchor>a8b99b40ef15748ffa349054d4da491fd</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" protection="private">
      <type>std::uint64_t</type>
      <name>m_LarvalPesticideDeaths</name>
      <anchorfile>classNoctua__Population__Manager.html</anchorfile>
      <anchor>a517bc18f0ceab43b64eca17b9d68f4ed</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" protection="private">
      <type>std::uint64_t</type>
      <name>m_FemalePesticideDeaths</name>
      <anchorfile>classNoctua__Population__Manager.html</anchorfile>
      <anchor>ac702618a172cfc2241bff76566db792b</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" protection="private">
      <type>std::uint64_t</type>
      <name>m_StarvationDeaths</name>
      <anchorfile>classNoctua__Population__Manager.html</anchorfile>
      <anchor>abbc6e97c2509e9ebb3eb4bd918048e1f</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" protection="private">
      <type>std::uint64_t</type>
      <name>m_PupationParasitismDeaths</name>
      <anchorfile>classNoctua__Population__Manager.html</anchorfile>
      <anchor>a10f1c5b1b0a11f7398b748a84cc52897</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" protection="private">
      <type>std::uint64_t</type>
      <name>m_SeventhInstarEntries</name>
      <anchorfile>classNoctua__Population__Manager.html</anchorfile>
      <anchor>a9d9a638d17decc8ad10dd60eb97f2115</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" protection="private">
      <type>std::uint64_t</type>
      <name>m_SeventhInstarAdults</name>
      <anchorfile>classNoctua__Population__Manager.html</anchorfile>
      <anchor>a83d5f347c90e6450f0ccd0bed0812e78</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" protection="private">
      <type>std::uint64_t</type>
      <name>m_FemaleEmergencesAtLastCensus</name>
      <anchorfile>classNoctua__Population__Manager.html</anchorfile>
      <anchor>a7e9dd5b4c9fcbf56ae75ab932e7641e7</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" protection="private">
      <type>std::uint64_t</type>
      <name>m_FemalesAliveAtLastCensus</name>
      <anchorfile>classNoctua__Population__Manager.html</anchorfile>
      <anchor>a33512c42d0cd716762cf4eb894a4a46a</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" protection="private">
      <type>std::uint64_t</type>
      <name>m_EggPesticideDeaths</name>
      <anchorfile>classNoctua__Population__Manager.html</anchorfile>
      <anchor>a017d0908b2e576cbf599ad6fa809cf2c</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" protection="private">
      <type>std::uint64_t</type>
      <name>m_PupalPesticideDeaths</name>
      <anchorfile>classNoctua__Population__Manager.html</anchorfile>
      <anchor>a7a83e3b9b676021825ab590d5378e320</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" protection="private">
      <type>std::uint64_t</type>
      <name>m_FirstLayingEvents</name>
      <anchorfile>classNoctua__Population__Manager.html</anchorfile>
      <anchor>a149e02322cdd9e71564de54acb13416c</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" protection="private">
      <type>std::uint64_t</type>
      <name>m_FirstBatchEggs</name>
      <anchorfile>classNoctua__Population__Manager.html</anchorfile>
      <anchor>a6ef9ec8ed085bf5af4bf3d5cae70e683</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" protection="private">
      <type>std::uint64_t</type>
      <name>m_LaterLayingEvents</name>
      <anchorfile>classNoctua__Population__Manager.html</anchorfile>
      <anchor>a9350e08ec25fab6551a73259acba8c4f</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" protection="private">
      <type>std::ofstream</type>
      <name>m_PhenologyOutput</name>
      <anchorfile>classNoctua__Population__Manager.html</anchorfile>
      <anchor>a20a7dde6bbac29bf0b7a36492df2e882</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" protection="private">
      <type>std::uint64_t</type>
      <name>m_YoungLarvaDays</name>
      <anchorfile>classNoctua__Population__Manager.html</anchorfile>
      <anchor>a323d73f0f42cea72bee368a9a63fc7cc</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" protection="private">
      <type>double</type>
      <name>m_YoungLarvalWetLosses</name>
      <anchorfile>classNoctua__Population__Manager.html</anchorfile>
      <anchor>a7028dc5a34c5f1851871d4791b112ef0</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" protection="private">
      <type>double</type>
      <name>m_YoungLarvalDryLosses</name>
      <anchorfile>classNoctua__Population__Manager.html</anchorfile>
      <anchor>af6ce69ce75984c0e55ee87d770dc67dc</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" protection="private">
      <type>double</type>
      <name>m_HostAreaM2</name>
      <anchorfile>classNoctua__Population__Manager.html</anchorfile>
      <anchor>a7c14e06f35eb57954abe58bd57a18238</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" protection="private">
      <type>std::vector&lt; char &gt;</type>
      <name>m_OutbreakThisYear</name>
      <anchorfile>classNoctua__Population__Manager.html</anchorfile>
      <anchor>a94bf96572440dd03e534b56a48114191</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" protection="private">
      <type>double</type>
      <name>m_OutbreakAreaThisYearM2</name>
      <anchorfile>classNoctua__Population__Manager.html</anchorfile>
      <anchor>a6b1f29d9a96c79d6d8925d24c580371a</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" protection="private">
      <type>double</type>
      <name>m_MaxPolygonLarvalDensityM2</name>
      <anchorfile>classNoctua__Population__Manager.html</anchorfile>
      <anchor>a77749622da8492f31d553dbd29f31a74</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" protection="private">
      <type>std::vector&lt; std::uint64_t &gt;</type>
      <name>m_Instar3PlusPerPolygon</name>
      <anchorfile>classNoctua__Population__Manager.html</anchorfile>
      <anchor>ad4b143138398617ec1139dd5dafd18e3</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" protection="private">
      <type>std::vector&lt; char &gt;</type>
      <name>m_OutbreakInstar3PlusThisYear</name>
      <anchorfile>classNoctua__Population__Manager.html</anchorfile>
      <anchor>acdac544c1dd8a0970e52691639bd0362</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" protection="private">
      <type>double</type>
      <name>m_OutbreakAreaInstar3PlusThisYearM2</name>
      <anchorfile>classNoctua__Population__Manager.html</anchorfile>
      <anchor>a72a2782d5feeb2de67ef90ae6e6294e6</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" protection="private">
      <type>double</type>
      <name>m_MaxPolygonInstar3PlusDensityM2</name>
      <anchorfile>classNoctua__Population__Manager.html</anchorfile>
      <anchor>a3c05fb12e84229b9809232d913d2e611</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" protection="private">
      <type>double</type>
      <name>m_S1DisplacementSumM</name>
      <anchorfile>classNoctua__Population__Manager.html</anchorfile>
      <anchor>af40a20dac4874511c944b31de6e838c6</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" protection="private">
      <type>std::uint64_t</type>
      <name>m_S1DisplacementCount</name>
      <anchorfile>classNoctua__Population__Manager.html</anchorfile>
      <anchor>a70e24fa66a3aefa9ca6ca867d651152e</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" protection="private">
      <type>double</type>
      <name>m_S1LightDisplacementSumM</name>
      <anchorfile>classNoctua__Population__Manager.html</anchorfile>
      <anchor>a0b41080836d3de56f507a6ea3cb0e17a</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" protection="private">
      <type>std::uint64_t</type>
      <name>m_S1LightDisplacementCount</name>
      <anchorfile>classNoctua__Population__Manager.html</anchorfile>
      <anchor>a8df466b3e89c755ff69ca1652f6ecf2d</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" protection="private">
      <type>double</type>
      <name>m_S1TrapDisplacementSumM</name>
      <anchorfile>classNoctua__Population__Manager.html</anchorfile>
      <anchor>a844a0a488933cdfdb42c8a303d1ae86f</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" protection="private">
      <type>std::array&lt; std::uint64_t, 6 &gt;</type>
      <name>m_S1TrapPairs</name>
      <anchorfile>classNoctua__Population__Manager.html</anchorfile>
      <anchor>a264325737739baf45cd7ff105a810f29</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" protection="private" static="yes">
      <type>static constexpr double</type>
      <name>OutbreakLarvaePerM2</name>
      <anchorfile>classNoctua__Population__Manager.html</anchorfile>
      <anchor>a74a7007a94af450e509a56cf9de226b6</anchor>
      <arglist></arglist>
    </member>
  </compound>
  <compound kind="struct">
    <name>Noctua_Population_Manager::HostView</name>
    <filename>structNoctua__Population__Manager_1_1HostView.html</filename>
    <member kind="variable">
      <type>std::uint64_t</type>
      <name>id</name>
      <anchorfile>structNoctua__Population__Manager_1_1HostView.html</anchorfile>
      <anchor>ab78633b3514722ea15a17ccef93ef1ea</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>int</type>
      <name>stage</name>
      <anchorfile>structNoctua__Population__Manager_1_1HostView.html</anchorfile>
      <anchor>a3c4c87398a1252597ee0b25696eef8ef</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>float</type>
      <name>x</name>
      <anchorfile>structNoctua__Population__Manager_1_1HostView.html</anchorfile>
      <anchor>a07026d12d9a4002e7f3cdec94ed35224</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>float</type>
      <name>y</name>
      <anchorfile>structNoctua__Population__Manager_1_1HostView.html</anchorfile>
      <anchor>a01a0de738a1606299cf794a0500f1eb7</anchor>
      <arglist></arglist>
    </member>
  </compound>
  <compound kind="struct">
    <name>Noctua_Population_Manager::LayingSite</name>
    <filename>structNoctua__Population__Manager_1_1LayingSite.html</filename>
    <member kind="variable">
      <type>int</type>
      <name>x</name>
      <anchorfile>structNoctua__Population__Manager_1_1LayingSite.html</anchorfile>
      <anchor>ae9d37cb768f0a884e2aae3d5b8e164d0</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>int</type>
      <name>y</name>
      <anchorfile>structNoctua__Population__Manager_1_1LayingSite.html</anchorfile>
      <anchor>aa9653ccbd5c571a38f83be19a06d97d3</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>double</type>
      <name>area_m2</name>
      <anchorfile>structNoctua__Population__Manager_1_1LayingSite.html</anchorfile>
      <anchor>a9ce4c71e8cc007200e8021b201185174</anchor>
      <arglist></arglist>
    </member>
  </compound>
  <compound kind="struct">
    <name>Noctua_Population_Manager::SurfaceCensusEntry</name>
    <filename>structNoctua__Population__Manager_1_1SurfaceCensusEntry.html</filename>
    <member kind="variable">
      <type>double</type>
      <name>progress</name>
      <anchorfile>structNoctua__Population__Manager_1_1SurfaceCensusEntry.html</anchorfile>
      <anchor>a311951f3e28c087c1e24afd33a317a7f</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>std::uint64_t</type>
      <name>at_least</name>
      <anchorfile>structNoctua__Population__Manager_1_1SurfaceCensusEntry.html</anchorfile>
      <anchor>a5ef47f92a2919df11d813cb5010113b1</anchor>
      <arglist></arglist>
    </member>
  </compound>
  <compound kind="struct">
    <name>Noctua_Population_Manager::SurfaceCensusRecord</name>
    <filename>structNoctua__Population__Manager_1_1SurfaceCensusRecord.html</filename>
    <member kind="variable">
      <type>std::size_t</type>
      <name>polygon</name>
      <anchorfile>structNoctua__Population__Manager_1_1SurfaceCensusRecord.html</anchorfile>
      <anchor>af8f211414644e1dec7a7f28b6e41aa63</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>double</type>
      <name>progress</name>
      <anchorfile>structNoctua__Population__Manager_1_1SurfaceCensusRecord.html</anchorfile>
      <anchor>a4e4ff27025702b6dcef489db56075d09</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>std::uint64_t</type>
      <name>count</name>
      <anchorfile>structNoctua__Population__Manager_1_1SurfaceCensusRecord.html</anchorfile>
      <anchor>af97201dc2625449e66bbdf31c4c812cd</anchor>
      <arglist></arglist>
    </member>
  </compound>
  <compound kind="class">
    <name>Noctua_Pupa</name>
    <filename>classNoctua__Pupa.html</filename>
    <base>Noctua_Base</base>
    <member kind="function">
      <type></type>
      <name>Noctua_Pupa</name>
      <anchorfile>classNoctua__Pupa.html</anchorfile>
      <anchor>a585896dc18f2b94e75d608af85e93c53</anchor>
      <arglist>(int x, int y, Landscape *landscape, Noctua_Population_Manager *manager, double progress=0.0)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>Step</name>
      <anchorfile>classNoctua__Pupa.html</anchorfile>
      <anchor>a12ef52ff3935e3cc4169a1e748a43618</anchor>
      <arglist>() override</arglist>
    </member>
    <member kind="function">
      <type>double</type>
      <name>DevelopmentProgress</name>
      <anchorfile>classNoctua__Pupa.html</anchorfile>
      <anchor>a85317552cc309bff5e36f71c57081115</anchor>
      <arglist>() const</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>SetFromSeventhInstar</name>
      <anchorfile>classNoctua__Pupa.html</anchorfile>
      <anchor>a9bef96bbc2bba1f16103d46250a8eff2</anchor>
      <arglist>(bool from_seventh_instar)</arglist>
    </member>
    <member kind="function" static="yes">
      <type>static void</type>
      <name>SetParameterValues</name>
      <anchorfile>classNoctua__Pupa.html</anchorfile>
      <anchor>a5b21cca82a6eea5cbaa3c8c5fa83afb6</anchor>
      <arglist>()</arglist>
    </member>
    <member kind="variable" static="yes">
      <type>static Noctua::PupalMortalityParameters</type>
      <name>m_PupalMortality</name>
      <anchorfile>classNoctua__Pupa.html</anchorfile>
      <anchor>ac03335792bfac89936b1b08b3b534a44</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" static="yes">
      <type>static std::array&lt; double, 3 &gt;</type>
      <name>m_MortalityBandEdgesC</name>
      <anchorfile>classNoctua__Pupa.html</anchorfile>
      <anchor>ad4664d10b5fe1d9d163715035db75f79</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" static="yes">
      <type>static ThermalPerformanceParameters</type>
      <name>m_DevelopmentCurve</name>
      <anchorfile>classNoctua__Pupa.html</anchorfile>
      <anchor>a59ceeb80192989e3156d86a716822f49</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" static="yes">
      <type>static double</type>
      <name>m_DevelopmentCutoffC</name>
      <anchorfile>classNoctua__Pupa.html</anchorfile>
      <anchor>a3a84a440ae337ea2b454c22acf997267</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" static="yes">
      <type>static double</type>
      <name>m_FemaleFraction</name>
      <anchorfile>classNoctua__Pupa.html</anchorfile>
      <anchor>af362fccc07caf2493c5dfbfdd22b25de</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" static="yes">
      <type>static Pollinator::ImmaturePesticideParameters</type>
      <name>m_PupalPesticide</name>
      <anchorfile>classNoctua__Pupa.html</anchorfile>
      <anchor>a4b2d344863210b96962c6f48309621e5</anchor>
      <arglist></arglist>
    </member>
    <member kind="function" protection="private">
      <type>NoctuaState</type>
      <name>st_Develop</name>
      <anchorfile>classNoctua__Pupa.html</anchorfile>
      <anchor>af76d3667368af66330984b40a42592b1</anchor>
      <arglist>()</arglist>
    </member>
    <member kind="function" protection="private">
      <type>bool</type>
      <name>DiesOfPesticide</name>
      <anchorfile>classNoctua__Pupa.html</anchorfile>
      <anchor>a9fc117e3207c870dc3a98f6e24910e7c</anchor>
      <arglist>()</arglist>
    </member>
    <member kind="function" protection="private">
      <type>bool</type>
      <name>DiesToday</name>
      <anchorfile>classNoctua__Pupa.html</anchorfile>
      <anchor>a744e8a11a35a5eb007413ddb564c51f4</anchor>
      <arglist>()</arglist>
    </member>
    <member kind="function" protection="private">
      <type>Noctua::WinterImmatureStage</type>
      <name>WinterStage</name>
      <anchorfile>classNoctua__Pupa.html</anchorfile>
      <anchor>aed0d6ef20881ffce736a5db3996f0674</anchor>
      <arglist>() const override</arglist>
    </member>
    <member kind="function" protection="private">
      <type>NoctuaState</type>
      <name>st_Emerge</name>
      <anchorfile>classNoctua__Pupa.html</anchorfile>
      <anchor>a4f5f998204d73e43e374b72a9c36edb0</anchor>
      <arglist>()</arglist>
    </member>
    <member kind="variable" protection="private">
      <type>double</type>
      <name>m_Progress</name>
      <anchorfile>classNoctua__Pupa.html</anchorfile>
      <anchor>a18b558a934bc60ae401ee635e48c89a3</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" protection="private">
      <type>double</type>
      <name>m_DevelopmentRateMultiplier</name>
      <anchorfile>classNoctua__Pupa.html</anchorfile>
      <anchor>a0f579e00f145b33c8257e0fce62e20b8</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" protection="private">
      <type>bool</type>
      <name>m_DevelopmentRateDrawn</name>
      <anchorfile>classNoctua__Pupa.html</anchorfile>
      <anchor>add985d5d5daa72d3539c627b1e8a54e7</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" protection="private">
      <type>bool</type>
      <name>m_FromSeventhInstar</name>
      <anchorfile>classNoctua__Pupa.html</anchorfile>
      <anchor>af6d26b34940da59e5817365326cde7a3</anchor>
      <arglist></arglist>
    </member>
  </compound>
  <compound kind="struct">
    <name>Pollinator::ElementAccessPoint</name>
    <filename>structPollinator_1_1ElementAccessPoint.html</filename>
    <member kind="variable">
      <type>int</type>
      <name>x</name>
      <anchorfile>structPollinator_1_1ElementAccessPoint.html</anchorfile>
      <anchor>ad87c123ef92c5d69faf11df5461f9c70</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>int</type>
      <name>y</name>
      <anchorfile>structPollinator_1_1ElementAccessPoint.html</anchorfile>
      <anchor>a540d05462ac8141fafb6863090211e93</anchor>
      <arglist></arglist>
    </member>
  </compound>
  <compound kind="struct">
    <name>Pollinator::EnergyCharge</name>
    <filename>structPollinator_1_1EnergyCharge.html</filename>
    <member kind="variable">
      <type>double</type>
      <name>paid_j</name>
      <anchorfile>structPollinator_1_1EnergyCharge.html</anchorfile>
      <anchor>a3ce5120f472a0ead0d057195273ebfd3</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>double</type>
      <name>unfunded_j</name>
      <anchorfile>structPollinator_1_1EnergyCharge.html</anchorfile>
      <anchor>a1f6037ad8b232551613a59c05a7a157d</anchor>
      <arglist></arglist>
    </member>
  </compound>
  <compound kind="struct">
    <name>Pollinator::EnergyDayRecord</name>
    <filename>structPollinator_1_1EnergyDayRecord.html</filename>
    <member kind="function">
      <type>double</type>
      <name>BalanceResidualJ</name>
      <anchorfile>structPollinator_1_1EnergyDayRecord.html</anchorfile>
      <anchor>a16eeb96bc8c938f0f6c7e26b1516027f</anchor>
      <arglist>() const</arglist>
    </member>
    <member kind="variable">
      <type>EnergyPools</type>
      <name>opening</name>
      <anchorfile>structPollinator_1_1EnergyDayRecord.html</anchorfile>
      <anchor>a331e8a9e29b988c3d10554d1187fdf98</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>EnergyPools</type>
      <name>closing</name>
      <anchorfile>structPollinator_1_1EnergyDayRecord.html</anchorfile>
      <anchor>ac802625117a08c74a2e8692683873750</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>GutContents</type>
      <name>opening_gut</name>
      <anchorfile>structPollinator_1_1EnergyDayRecord.html</anchorfile>
      <anchor>a9c00211fce72278555e821755bde0c98</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>GutContents</type>
      <name>closing_gut</name>
      <anchorfile>structPollinator_1_1EnergyDayRecord.html</anchorfile>
      <anchor>a3131193c2e29dc6b487a4af51e0defdc</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>double</type>
      <name>nectar_fed_ul</name>
      <anchorfile>structPollinator_1_1EnergyDayRecord.html</anchorfile>
      <anchor>adf7a68cdec1f46c722def8da9955c624</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>double</type>
      <name>pollen_fed_ul</name>
      <anchorfile>structPollinator_1_1EnergyDayRecord.html</anchorfile>
      <anchor>a57f50bd64444e114f518f2ecc7e1f292</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>double</type>
      <name>nectar_assimilated_j</name>
      <anchorfile>structPollinator_1_1EnergyDayRecord.html</anchorfile>
      <anchor>a8f939d147b436d3e959df4506bec895b</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>double</type>
      <name>flight_seconds</name>
      <anchorfile>structPollinator_1_1EnergyDayRecord.html</anchorfile>
      <anchor>a61d9686a62b8291722f762cfb0444fd4</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>double</type>
      <name>nonflight_seconds</name>
      <anchorfile>structPollinator_1_1EnergyDayRecord.html</anchorfile>
      <anchor>aa78d9a753ac7862a952710052180951a</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>double</type>
      <name>flight_cost_j</name>
      <anchorfile>structPollinator_1_1EnergyDayRecord.html</anchorfile>
      <anchor>acf1023ff72e43c1ad373a70af8798279</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>double</type>
      <name>nonflight_cost_j</name>
      <anchorfile>structPollinator_1_1EnergyDayRecord.html</anchorfile>
      <anchor>acb1ac02f5c723b426c988bd9a22b49e8</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>double</type>
      <name>egg_cost_j</name>
      <anchorfile>structPollinator_1_1EnergyDayRecord.html</anchorfile>
      <anchor>aff275a51071e626c61fddf6b706998c0</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>double</type>
      <name>reserve_mobilised_j</name>
      <anchorfile>structPollinator_1_1EnergyDayRecord.html</anchorfile>
      <anchor>aeb3fa2f583bc3a52e8f3428e976239e5</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>double</type>
      <name>storage_loss_j</name>
      <anchorfile>structPollinator_1_1EnergyDayRecord.html</anchorfile>
      <anchor>a23e91fe6d23e9da234c331a52332f0b7</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>double</type>
      <name>unaccepted_j</name>
      <anchorfile>structPollinator_1_1EnergyDayRecord.html</anchorfile>
      <anchor>ab91841254ce823bb94cf2e1a31e94bc1</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>double</type>
      <name>unfunded_j</name>
      <anchorfile>structPollinator_1_1EnergyDayRecord.html</anchorfile>
      <anchor>a4f22a00fe3ebe856247238c5d1a76f40</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>int</type>
      <name>forage_visits</name>
      <anchorfile>structPollinator_1_1EnergyDayRecord.html</anchorfile>
      <anchor>ac8022c9b1c90e3cb9553dad10464b91f</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>int</type>
      <name>meals</name>
      <anchorfile>structPollinator_1_1EnergyDayRecord.html</anchorfile>
      <anchor>a6ebb29557082c9172622f0cb27388ae9</anchor>
      <arglist></arglist>
    </member>
  </compound>
  <compound kind="struct">
    <name>Pollinator::EnergyDaySnapshot</name>
    <filename>structPollinator_1_1EnergyDaySnapshot.html</filename>
    <member kind="variable">
      <type>GutContents</type>
      <name>gut</name>
      <anchorfile>structPollinator_1_1EnergyDaySnapshot.html</anchorfile>
      <anchor>a2ea299a20b198d84fa91047abdedd5f1</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>EnergyPools</type>
      <name>pools</name>
      <anchorfile>structPollinator_1_1EnergyDaySnapshot.html</anchorfile>
      <anchor>add99cda712fab7d952aa592d65e23618</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>double</type>
      <name>seconds_used</name>
      <anchorfile>structPollinator_1_1EnergyDaySnapshot.html</anchorfile>
      <anchor>ad1e9c46f7ddecbc8a2dee9793736b401</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>EnergyDayRecord</type>
      <name>record</name>
      <anchorfile>structPollinator_1_1EnergyDaySnapshot.html</anchorfile>
      <anchor>af32eb2843682e6c3113a4bf10239cc93</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>double</type>
      <name>pollen_passed_ul</name>
      <anchorfile>structPollinator_1_1EnergyDaySnapshot.html</anchorfile>
      <anchor>aaa7e770667d99a8437e8fc4bdef0cafc</anchor>
      <arglist></arglist>
    </member>
  </compound>
  <compound kind="struct">
    <name>Pollinator::EnergyParameters</name>
    <filename>structPollinator_1_1EnergyParameters.html</filename>
    <member kind="variable">
      <type>double</type>
      <name>max_nectar_fraction</name>
      <anchorfile>structPollinator_1_1EnergyParameters.html</anchorfile>
      <anchor>a931385e0a6276d1a7be2f90c5b84dc95</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>double</type>
      <name>max_pollen_fraction</name>
      <anchorfile>structPollinator_1_1EnergyParameters.html</anchorfile>
      <anchor>a149eb6617613e02fb13ba53c9ae27955</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>double</type>
      <name>gut_turnover_hours</name>
      <anchorfile>structPollinator_1_1EnergyParameters.html</anchorfile>
      <anchor>a8101a59afbbea32485e6b90e82ae7f5f</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>double</type>
      <name>reserve_storage_efficiency</name>
      <anchorfile>structPollinator_1_1EnergyParameters.html</anchorfile>
      <anchor>ae9874d21e2612819c4dd61cee26241fc</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>double</type>
      <name>deficit_tolerance_j</name>
      <anchorfile>structPollinator_1_1EnergyParameters.html</anchorfile>
      <anchor>a1a1f58837094ac5f783cc660ef7fc178</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>double</type>
      <name>nectar_density_mg_per_ul</name>
      <anchorfile>structPollinator_1_1EnergyParameters.html</anchorfile>
      <anchor>a5339defe5248eec6699e17070c61c31c</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>double</type>
      <name>nectar_sugar_fraction</name>
      <anchorfile>structPollinator_1_1EnergyParameters.html</anchorfile>
      <anchor>ae57ad8856320067e2cc1649abaf73d99</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>double</type>
      <name>sugar_energy_j_per_mg</name>
      <anchorfile>structPollinator_1_1EnergyParameters.html</anchorfile>
      <anchor>ad61fa4ba9da922b83f167bbdb4cf626a</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>double</type>
      <name>assimilation_efficiency</name>
      <anchorfile>structPollinator_1_1EnergyParameters.html</anchorfile>
      <anchor>a3f82bd2c32ddb99feb9452507ca371fe</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>double</type>
      <name>egg_energy_j</name>
      <anchorfile>structPollinator_1_1EnergyParameters.html</anchorfile>
      <anchor>aa8e79e38dd249ceb5c9366e789dfc499</anchor>
      <arglist></arglist>
    </member>
  </compound>
  <compound kind="struct">
    <name>Pollinator::EnergyPools</name>
    <filename>structPollinator_1_1EnergyPools.html</filename>
    <member kind="variable">
      <type>double</type>
      <name>short_term_j</name>
      <anchorfile>structPollinator_1_1EnergyPools.html</anchorfile>
      <anchor>a160e375685d5fc1718b2498e0abea761</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>double</type>
      <name>reserve_j</name>
      <anchorfile>structPollinator_1_1EnergyPools.html</anchorfile>
      <anchor>a5e6eb267a07fa9213a5ac86ae36628bf</anchor>
      <arglist></arglist>
    </member>
  </compound>
  <compound kind="class">
    <name>Pollinator::FlowerPatchSupply</name>
    <filename>classPollinator_1_1FlowerPatchSupply.html</filename>
    <member kind="function">
      <type></type>
      <name>FlowerPatchSupply</name>
      <anchorfile>classPollinator_1_1FlowerPatchSupply.html</anchorfile>
      <anchor>a3694fbce69b9c864de84be3fd1cb0ecd</anchor>
      <arglist>(Landscape *landscape)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>SetCompetitionShare</name>
      <anchorfile>classPollinator_1_1FlowerPatchSupply.html</anchorfile>
      <anchor>aa62354434fdff241eb9eaa674ebca9b5</anchor>
      <arglist>(double share)</arglist>
    </member>
    <member kind="function">
      <type>double</type>
      <name>CompetitionShare</name>
      <anchorfile>classPollinator_1_1FlowerPatchSupply.html</anchorfile>
      <anchor>a93bec28cd5c3d1a6285af77f2b966d90</anchor>
      <arglist>() const</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>RebuildCatalogues</name>
      <anchorfile>classPollinator_1_1FlowerPatchSupply.html</anchorfile>
      <anchor>a14c9b4e39d19e609e2a299c3c3798989</anchor>
      <arglist>()</arglist>
    </member>
    <member kind="function">
      <type>StandingFlowerFood</type>
      <name>FoodAt</name>
      <anchorfile>classPollinator_1_1FlowerPatchSupply.html</anchorfile>
      <anchor>a78824609435122a49ce53e40ac542eb7</anchor>
      <arglist>(int x, int y) const</arglist>
    </member>
    <member kind="function">
      <type>TakenFlowerFood</type>
      <name>Take</name>
      <anchorfile>classPollinator_1_1FlowerPatchSupply.html</anchorfile>
      <anchor>acf55d83fb9f51a93c1bfd1076fcd14ad</anchor>
      <arglist>(int patch_id, FlowerResourceKind kind, double nutrient_mg)</arglist>
    </member>
    <member kind="function">
      <type>std::vector&lt; FoodPatchCandidate &gt;</type>
      <name>PatchesInRange</name>
      <anchorfile>classPollinator_1_1FlowerPatchSupply.html</anchorfile>
      <anchor>aa71d3204dd661b05e46193d003316d83</anchor>
      <arglist>(int x, int y, FlowerResourceKind kind, double maximum_distance) const</arglist>
    </member>
    <member kind="function" protection="private">
      <type>double</type>
      <name>RemoveResource</name>
      <anchorfile>classPollinator_1_1FlowerPatchSupply.html</anchorfile>
      <anchor>a6e2ee499685c75070fac90843b1d387d</anchor>
      <arglist>(int patch_id, bool pollen, double requested_quantity)</arglist>
    </member>
    <member kind="function" protection="private">
      <type>bool</type>
      <name>Stocked</name>
      <anchorfile>classPollinator_1_1FlowerPatchSupply.html</anchorfile>
      <anchor>a1f761219b49c6d6237e976ac8d17eaff</anchor>
      <arglist>(int patch_id, bool pollen) const</arglist>
    </member>
    <member kind="variable" protection="private">
      <type>Landscape *</type>
      <name>m_TheLandscape</name>
      <anchorfile>classPollinator_1_1FlowerPatchSupply.html</anchorfile>
      <anchor>a6e2636d86f8ed9708e59f6ee0f7b6e84</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" protection="private">
      <type>double</type>
      <name>m_CompetitionShare</name>
      <anchorfile>classPollinator_1_1FlowerPatchSupply.html</anchorfile>
      <anchor>a01f8e8a68bae64d013584f98974c32ca</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" protection="private">
      <type>std::vector&lt; signed char &gt;</type>
      <name>m_StockedPollen</name>
      <anchorfile>classPollinator_1_1FlowerPatchSupply.html</anchorfile>
      <anchor>a73d8c541bbc6236b367294309b75ad97</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" protection="private">
      <type>std::vector&lt; signed char &gt;</type>
      <name>m_StockedNectar</name>
      <anchorfile>classPollinator_1_1FlowerPatchSupply.html</anchorfile>
      <anchor>abeff398528539c3ad9513b1a1925d8e9</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" protection="private">
      <type>std::vector&lt; ElementAccessPoint &gt;</type>
      <name>m_AccessPoints</name>
      <anchorfile>classPollinator_1_1FlowerPatchSupply.html</anchorfile>
      <anchor>a2bdd11b2a79217356df682912866b097</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" protection="private">
      <type>FoodPatchCatalogue</type>
      <name>m_PollenPatchCatalogue</name>
      <anchorfile>classPollinator_1_1FlowerPatchSupply.html</anchorfile>
      <anchor>ad7d6007e65b79e1bc3c908da2892da1a</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" protection="private">
      <type>FoodPatchCatalogue</type>
      <name>m_NectarPatchCatalogue</name>
      <anchorfile>classPollinator_1_1FlowerPatchSupply.html</anchorfile>
      <anchor>a2322ad69151fd35e1f4495ada5e2b97c</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" protection="private" static="yes">
      <type>static constexpr signed char</type>
      <name>StockUnknown</name>
      <anchorfile>classPollinator_1_1FlowerPatchSupply.html</anchorfile>
      <anchor>a6aac662450e72503b5bdb5c117284a12</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" protection="private" static="yes">
      <type>static constexpr signed char</type>
      <name>StockNo</name>
      <anchorfile>classPollinator_1_1FlowerPatchSupply.html</anchorfile>
      <anchor>a0b5285f0e8a4a2503fd52481a0cfb92b</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" protection="private" static="yes">
      <type>static constexpr signed char</type>
      <name>StockYes</name>
      <anchorfile>classPollinator_1_1FlowerPatchSupply.html</anchorfile>
      <anchor>a49245a909161410cfed3e3066fbd78c3</anchor>
      <arglist></arglist>
    </member>
  </compound>
  <compound kind="struct">
    <name>Pollinator::FoodPatch</name>
    <filename>structPollinator_1_1FoodPatch.html</filename>
    <member kind="variable">
      <type>int</type>
      <name>patch_id</name>
      <anchorfile>structPollinator_1_1FoodPatch.html</anchorfile>
      <anchor>a9db878883ad41c3521777cf7fc850ec4</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>int</type>
      <name>x</name>
      <anchorfile>structPollinator_1_1FoodPatch.html</anchorfile>
      <anchor>abed9b68140902315f17a54e221bd92b8</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>int</type>
      <name>y</name>
      <anchorfile>structPollinator_1_1FoodPatch.html</anchorfile>
      <anchor>a793cf60a9f00c15b6b7c496ae3d4a3f9</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>double</type>
      <name>attractiveness</name>
      <anchorfile>structPollinator_1_1FoodPatch.html</anchorfile>
      <anchor>aa5d34af4e85afc78581e306eed4f26b3</anchor>
      <arglist></arglist>
    </member>
  </compound>
  <compound kind="struct">
    <name>Pollinator::FoodPatchCandidate</name>
    <filename>structPollinator_1_1FoodPatchCandidate.html</filename>
    <member kind="variable">
      <type>int</type>
      <name>patch_id</name>
      <anchorfile>structPollinator_1_1FoodPatchCandidate.html</anchorfile>
      <anchor>ad6d3706abb525e0bff4c9ca2af8dd4e1</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>int</type>
      <name>x</name>
      <anchorfile>structPollinator_1_1FoodPatchCandidate.html</anchorfile>
      <anchor>ac8c6e3a09c5ef77b100538f505c7cf6f</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>int</type>
      <name>y</name>
      <anchorfile>structPollinator_1_1FoodPatchCandidate.html</anchorfile>
      <anchor>ae3d50a3064963ec5882f174f67e691f3</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>double</type>
      <name>distance</name>
      <anchorfile>structPollinator_1_1FoodPatchCandidate.html</anchorfile>
      <anchor>af67234b02f9a4a4306c86874f5e9fdc4</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>double</type>
      <name>attractiveness</name>
      <anchorfile>structPollinator_1_1FoodPatchCandidate.html</anchorfile>
      <anchor>adb0a23a3d4e57c2fa17e817f07641558</anchor>
      <arglist></arglist>
    </member>
  </compound>
  <compound kind="class">
    <name>Pollinator::FoodPatchCatalogue</name>
    <filename>classPollinator_1_1FoodPatchCatalogue.html</filename>
    <member kind="function">
      <type>void</type>
      <name>Rebuild</name>
      <anchorfile>classPollinator_1_1FoodPatchCatalogue.html</anchorfile>
      <anchor>a89c15ce568a18517d3a99009d65c2fc6</anchor>
      <arglist>(int landscape_width, int landscape_height, std::vector&lt; FoodPatch &gt; patches)</arglist>
    </member>
    <member kind="function">
      <type>const std::vector&lt; FoodPatch &gt; &amp;</type>
      <name>Patches</name>
      <anchorfile>classPollinator_1_1FoodPatchCatalogue.html</anchorfile>
      <anchor>ac357bf472085ce9ba86de747c429424b</anchor>
      <arglist>() const</arglist>
    </member>
    <member kind="function">
      <type>std::vector&lt; FoodPatchCandidate &gt;</type>
      <name>QueryCandidates</name>
      <anchorfile>classPollinator_1_1FoodPatchCatalogue.html</anchorfile>
      <anchor>ab0541664635de3a72c10abcda3e1d221</anchor>
      <arglist>(int from_x, int from_y, double maximum_distance) const</arglist>
    </member>
    <member kind="function" protection="private" static="yes">
      <type>static std::vector&lt; int &gt;</type>
      <name>CellsWithinReach</name>
      <anchorfile>classPollinator_1_1FoodPatchCatalogue.html</anchorfile>
      <anchor>a51c6a20562938409d2d12e7fe7d584ac</anchor>
      <arglist>(int from, int reach, int extent, int cell_count)</arglist>
    </member>
    <member kind="function" protection="private" static="yes">
      <type>static int</type>
      <name>CellOf</name>
      <anchorfile>classPollinator_1_1FoodPatchCatalogue.html</anchorfile>
      <anchor>a6e8a11c77df834ea7f25f180ebe60003</anchor>
      <arglist>(int position, int extent, int cell_count)</arglist>
    </member>
    <member kind="variable" protection="private">
      <type>int</type>
      <name>m_LandscapeWidth</name>
      <anchorfile>classPollinator_1_1FoodPatchCatalogue.html</anchorfile>
      <anchor>a032067220a4bd88ce473f2cd0532cdfd</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" protection="private">
      <type>int</type>
      <name>m_LandscapeHeight</name>
      <anchorfile>classPollinator_1_1FoodPatchCatalogue.html</anchorfile>
      <anchor>a8b98dd7840fac1a00c7df0e41f50702c</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" protection="private">
      <type>std::vector&lt; FoodPatch &gt;</type>
      <name>m_Patches</name>
      <anchorfile>classPollinator_1_1FoodPatchCatalogue.html</anchorfile>
      <anchor>a87b1e2a8d1e18f072a399353d3cc2ace</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" protection="private">
      <type>int</type>
      <name>m_CellsX</name>
      <anchorfile>classPollinator_1_1FoodPatchCatalogue.html</anchorfile>
      <anchor>acc08258eae34596c8728e6b0ac868099</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" protection="private">
      <type>int</type>
      <name>m_CellsY</name>
      <anchorfile>classPollinator_1_1FoodPatchCatalogue.html</anchorfile>
      <anchor>a373d974ac66c1c5ec95be5c6e5014dd0</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" protection="private">
      <type>std::vector&lt; int &gt;</type>
      <name>m_CellStart</name>
      <anchorfile>classPollinator_1_1FoodPatchCatalogue.html</anchorfile>
      <anchor>a57ae75152a76de997853aefeca46e59b</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" protection="private">
      <type>std::vector&lt; int &gt;</type>
      <name>m_CellPatches</name>
      <anchorfile>classPollinator_1_1FoodPatchCatalogue.html</anchorfile>
      <anchor>aa6ba3088657e333a8ea21a00b2f1fa60</anchor>
      <arglist></arglist>
    </member>
  </compound>
  <compound kind="struct">
    <name>Pollinator::FoodPatchSearchParameters</name>
    <filename>structPollinator_1_1FoodPatchSearchParameters.html</filename>
    <member kind="variable">
      <type>double</type>
      <name>maximum_distance</name>
      <anchorfile>structPollinator_1_1FoodPatchSearchParameters.html</anchorfile>
      <anchor>a58998ca6e29e20fb341259dbf51465a6</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>double</type>
      <name>distance_offset</name>
      <anchorfile>structPollinator_1_1FoodPatchSearchParameters.html</anchorfile>
      <anchor>acdf7adad1aea4a0b2ee2f77344c5d56f</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>double</type>
      <name>distance_exponent</name>
      <anchorfile>structPollinator_1_1FoodPatchSearchParameters.html</anchorfile>
      <anchor>a7e3109c584af8c00873cde8081c653d9</anchor>
      <arglist></arglist>
    </member>
  </compound>
  <compound kind="struct">
    <name>Pollinator::FoodPatchTarget</name>
    <filename>structPollinator_1_1FoodPatchTarget.html</filename>
    <member kind="variable">
      <type>int</type>
      <name>patch_id</name>
      <anchorfile>structPollinator_1_1FoodPatchTarget.html</anchorfile>
      <anchor>a954250ce814ef6a97a43f43a1be8f190</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>int</type>
      <name>x</name>
      <anchorfile>structPollinator_1_1FoodPatchTarget.html</anchorfile>
      <anchor>ac3dfeb30d5b52f59ecad028658cf5ccb</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>int</type>
      <name>y</name>
      <anchorfile>structPollinator_1_1FoodPatchTarget.html</anchorfile>
      <anchor>aa940048f7cfd6e1050f5af6d74a67004</anchor>
      <arglist></arglist>
    </member>
  </compound>
  <compound kind="struct">
    <name>Pollinator::GutContents</name>
    <filename>structPollinator_1_1GutContents.html</filename>
    <member kind="variable">
      <type>double</type>
      <name>nectar_ul</name>
      <anchorfile>structPollinator_1_1GutContents.html</anchorfile>
      <anchor>a387324487c0f7fe287229944fd3e8e07</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>double</type>
      <name>pollen_ul</name>
      <anchorfile>structPollinator_1_1GutContents.html</anchorfile>
      <anchor>a8d08585224a185ae46a37b2733517bcd</anchor>
      <arglist></arglist>
    </member>
  </compound>
  <compound kind="struct">
    <name>Pollinator::ImmaturePesticideParameters</name>
    <filename>structPollinator_1_1ImmaturePesticideParameters.html</filename>
    <member kind="variable">
      <type>bool</type>
      <name>threshold_based_response</name>
      <anchorfile>structPollinator_1_1ImmaturePesticideParameters.html</anchorfile>
      <anchor>ab819eeb6795ec982afc1da85be98fdcf</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>double</type>
      <name>effect_probability</name>
      <anchorfile>structPollinator_1_1ImmaturePesticideParameters.html</anchorfile>
      <anchor>a4e46e2225b0e5f25e90d8e45b000c8c8</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>double</type>
      <name>threshold_ng</name>
      <anchorfile>structPollinator_1_1ImmaturePesticideParameters.html</anchorfile>
      <anchor>a05384343a07ac331ab5528390b81111b</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>double</type>
      <name>overspray_body_surface_m2</name>
      <anchorfile>structPollinator_1_1ImmaturePesticideParameters.html</anchorfile>
      <anchor>ab16f94885cf96bdbc15024ca8114ba81</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>double</type>
      <name>absorption_rate_overspray</name>
      <anchorfile>structPollinator_1_1ImmaturePesticideParameters.html</anchorfile>
      <anchor>a487c15a8825ce3a567df8d9d59935cc3</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>double</type>
      <name>contact_body_surface_m2</name>
      <anchorfile>structPollinator_1_1ImmaturePesticideParameters.html</anchorfile>
      <anchor>a3bdb985398ee8f7f5f6edfd986e3de13</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>double</type>
      <name>absorption_rate_contact</name>
      <anchorfile>structPollinator_1_1ImmaturePesticideParameters.html</anchorfile>
      <anchor>a3959dac00e1f19f142a78e9b316ab750</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>double</type>
      <name>decay_rate</name>
      <anchorfile>structPollinator_1_1ImmaturePesticideParameters.html</anchorfile>
      <anchor>a88b89214c7bc736811d07e1c24e70e9d</anchor>
      <arglist></arglist>
    </member>
  </compound>
  <compound kind="class">
    <name>Pollinator::ImmaturePesticideResponse</name>
    <filename>classPollinator_1_1ImmaturePesticideResponse.html</filename>
    <member kind="function">
      <type>bool</type>
      <name>StartDay</name>
      <anchorfile>classPollinator_1_1ImmaturePesticideResponse.html</anchorfile>
      <anchor>ac314bd82387299fb4775d116dc401234</anchor>
      <arglist>(TAnimalToxicity &amp;animal, const ImmaturePesticideParameters &amp;p, long today)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>TakeOverspray</name>
      <anchorfile>classPollinator_1_1ImmaturePesticideResponse.html</anchorfile>
      <anchor>a7bfccd3f1e1f1ab828005152c97868bc</anchor>
      <arglist>(TAnimalToxicity &amp;animal, const ImmaturePesticideParameters &amp;p) const</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>TakeDriftOverspray</name>
      <anchorfile>classPollinator_1_1ImmaturePesticideResponse.html</anchorfile>
      <anchor>a7589b85b59e0f4339fd5ed4e12f70953</anchor>
      <arglist>(TAnimalToxicity &amp;animal, const ImmaturePesticideParameters &amp;p) const</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>TakeContact</name>
      <anchorfile>classPollinator_1_1ImmaturePesticideResponse.html</anchorfile>
      <anchor>a1f7e366800d8abb7ec139048b1bef0d2</anchor>
      <arglist>(TAnimalToxicity &amp;animal, const ImmaturePesticideParameters &amp;p) const</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>TakeLeafIntake</name>
      <anchorfile>classPollinator_1_1ImmaturePesticideResponse.html</anchorfile>
      <anchor>a9fa030bed0cdce2fd05b833a5d64afff</anchor>
      <arglist>(TAnimalToxicity &amp;animal, double leaf_eaten_m2) const</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>AddLeafIntake</name>
      <anchorfile>classPollinator_1_1ImmaturePesticideResponse.html</anchorfile>
      <anchor>a8ff48bce4f2f806ef5920509f0e607f3</anchor>
      <arglist>(TAnimalToxicity &amp;animal, const std::vector&lt; double &gt; &amp;leaf_residue_g_per_m2, double leaf_eaten_m2) const</arglist>
    </member>
    <member kind="function">
      <type>bool</type>
      <name>KillsToday</name>
      <anchorfile>classPollinator_1_1ImmaturePesticideResponse.html</anchorfile>
      <anchor>a80cb770a5b49e075808cb485e3b42c50</anchor>
      <arglist>(TAnimalToxicity &amp;animal, const ImmaturePesticideParameters &amp;p)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>PassOn</name>
      <anchorfile>classPollinator_1_1ImmaturePesticideResponse.html</anchorfile>
      <anchor>ad4bbf1de5452ad11e21323769a7acb5d</anchor>
      <arglist>(TAnimalToxicity &amp;from, TAnimalToxicity &amp;to, ImmaturePesticideResponse *to_response) const</arglist>
    </member>
    <member kind="function" static="yes">
      <type>static bool</type>
      <name>EngineOn</name>
      <anchorfile>classPollinator_1_1ImmaturePesticideResponse.html</anchorfile>
      <anchor>a796395366c5f8e99e4aff4aa62a58319</anchor>
      <arglist>()</arglist>
    </member>
    <member kind="variable" protection="private">
      <type>double</type>
      <name>m_TestedBurdenG</name>
      <anchorfile>classPollinator_1_1ImmaturePesticideResponse.html</anchorfile>
      <anchor>a97efba1959c7ae2a725217cfbf21ff64</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" protection="private">
      <type>long</type>
      <name>m_LastDay</name>
      <anchorfile>classPollinator_1_1ImmaturePesticideResponse.html</anchorfile>
      <anchor>a8e7e795a505e9673d33384c5622d35a8</anchor>
      <arglist></arglist>
    </member>
  </compound>
  <compound kind="struct">
    <name>Pollinator::LocalFlowerResource</name>
    <filename>structPollinator_1_1LocalFlowerResource.html</filename>
    <member kind="variable">
      <type>double</type>
      <name>curve_quantity</name>
      <anchorfile>structPollinator_1_1LocalFlowerResource.html</anchorfile>
      <anchor>a9947b557e0f2dc9cbbb0b60543172258</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>double</type>
      <name>curve_quality</name>
      <anchorfile>structPollinator_1_1LocalFlowerResource.html</anchorfile>
      <anchor>a03f76390f15d102f56fefe960ac36481</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>double</type>
      <name>local_quantity</name>
      <anchorfile>structPollinator_1_1LocalFlowerResource.html</anchorfile>
      <anchor>aa87dd09d75feb5762e2e853988e0cc94</anchor>
      <arglist></arglist>
    </member>
  </compound>
  <compound kind="struct">
    <name>Pollinator::PatchLeavingParameters</name>
    <filename>structPollinator_1_1PatchLeavingParameters.html</filename>
    <member kind="variable">
      <type>double</type>
      <name>base_probability</name>
      <anchorfile>structPollinator_1_1PatchLeavingParameters.html</anchorfile>
      <anchor>ace1dd7efc8fa1eb2067b9b56badb6573</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>double</type>
      <name>time_coefficient_per_h</name>
      <anchorfile>structPollinator_1_1PatchLeavingParameters.html</anchorfile>
      <anchor>ab80afe5111575261f881b94dd10a76a5</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>double</type>
      <name>reference_food_density_mg_per_m2</name>
      <anchorfile>structPollinator_1_1PatchLeavingParameters.html</anchorfile>
      <anchor>a5dcee60a84cf67606f66c3eba8e62626</anchor>
      <arglist></arglist>
    </member>
  </compound>
  <compound kind="struct">
    <name>Pollinator::PatchResidence</name>
    <filename>structPollinator_1_1PatchResidence.html</filename>
    <member kind="variable">
      <type>GutContents</type>
      <name>intake</name>
      <anchorfile>structPollinator_1_1PatchResidence.html</anchorfile>
      <anchor>a74a06cf0042d927121943647c15972b7</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>GutContents</type>
      <name>peak_gut</name>
      <anchorfile>structPollinator_1_1PatchResidence.html</anchorfile>
      <anchor>a5f848229b4ee028b7966f9e2fdd06849</anchor>
      <arglist></arglist>
    </member>
  </compound>
  <compound kind="struct">
    <name>Pollinator::PesticideParameters</name>
    <filename>structPollinator_1_1PesticideParameters.html</filename>
    <member kind="variable">
      <type>double</type>
      <name>effect_probability</name>
      <anchorfile>structPollinator_1_1PesticideParameters.html</anchorfile>
      <anchor>a8a8d18f9c98c1060518f40e6a64b5437</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>double</type>
      <name>threshold</name>
      <anchorfile>structPollinator_1_1PesticideParameters.html</anchorfile>
      <anchor>a4681ce9bc6aa33384fc60a3c04ffe296</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>double</type>
      <name>decay_rate</name>
      <anchorfile>structPollinator_1_1PesticideParameters.html</anchorfile>
      <anchor>ac773b1cc0cc9d01c865063aa4cdb96c9</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>double</type>
      <name>overspray_chance</name>
      <anchorfile>structPollinator_1_1PesticideParameters.html</anchorfile>
      <anchor>a93500f6d685263d406075361aa9e3ff5</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>double</type>
      <name>absorption_rate_contact</name>
      <anchorfile>structPollinator_1_1PesticideParameters.html</anchorfile>
      <anchor>a1a02a8d0142e1d1d0fbde79449dc6d7d</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>double</type>
      <name>absorption_rate_overspray</name>
      <anchorfile>structPollinator_1_1PesticideParameters.html</anchorfile>
      <anchor>a299e1bb2677b76ef2e582c2a1d4cbc6c</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>double</type>
      <name>overspray_body_surface_m2</name>
      <anchorfile>structPollinator_1_1PesticideParameters.html</anchorfile>
      <anchor>a48140ef464c9cddbb897e80a7b1316a7</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>double</type>
      <name>contact_body_surface_m2</name>
      <anchorfile>structPollinator_1_1PesticideParameters.html</anchorfile>
      <anchor>a1bf1c78644cba341e831e5b29c5aa7aa</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>bool</type>
      <name>threshold_based_response</name>
      <anchorfile>structPollinator_1_1PesticideParameters.html</anchorfile>
      <anchor>a2a883abba2cd05aeac5de05b904a581b</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>bool</type>
      <name>damage_based_response</name>
      <anchorfile>structPollinator_1_1PesticideParameters.html</anchorfile>
      <anchor>af9d8786856e329a9dddf256d6a8e203d</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>std::string</type>
      <name>tktd_ecags_file</name>
      <anchorfile>structPollinator_1_1PesticideParameters.html</anchorfile>
      <anchor>afb64a0a13a212f75dbe68d7cc8631194</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>bool</type>
      <name>tktd_parameter_samples_on</name>
      <anchorfile>structPollinator_1_1PesticideParameters.html</anchorfile>
      <anchor>a8bd2e23b5131ec0690d400180e7b16e8</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>bool</type>
      <name>intake_exposure_on</name>
      <anchorfile>structPollinator_1_1PesticideParameters.html</anchorfile>
      <anchor>ab980df93165e55ad1f07d16727eb69d9</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>bool</type>
      <name>topical_exposure_on</name>
      <anchorfile>structPollinator_1_1PesticideParameters.html</anchorfile>
      <anchor>a41839ac641a42b08c387e76f02ea5e58</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>bool</type>
      <name>surface_contact_exposure_on</name>
      <anchorfile>structPollinator_1_1PesticideParameters.html</anchorfile>
      <anchor>afe4af554088fd36ba7b1da688f176748</anchor>
      <arglist></arglist>
    </member>
  </compound>
  <compound kind="struct">
    <name>Pollinator::StandingFlowerFood</name>
    <filename>structPollinator_1_1StandingFlowerFood.html</filename>
    <member kind="variable">
      <type>int</type>
      <name>patch_id</name>
      <anchorfile>structPollinator_1_1StandingFlowerFood.html</anchorfile>
      <anchor>adb1ab9946406b10041f49787122f09d5</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>double</type>
      <name>area_m2</name>
      <anchorfile>structPollinator_1_1StandingFlowerFood.html</anchorfile>
      <anchor>a8e22301359e1aef8e7f91f37b21dc0ab</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>double</type>
      <name>nectar_mg</name>
      <anchorfile>structPollinator_1_1StandingFlowerFood.html</anchorfile>
      <anchor>a1689be0f2268971f7a4ce4c70a63a40c</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>double</type>
      <name>pollen_mg</name>
      <anchorfile>structPollinator_1_1StandingFlowerFood.html</anchorfile>
      <anchor>af34ed6f354a5a91f58f6e1e9c4d1cf66</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>bool</type>
      <name>nectar_reachable</name>
      <anchorfile>structPollinator_1_1StandingFlowerFood.html</anchorfile>
      <anchor>a926025432ea611b5506992061f568e64</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>bool</type>
      <name>pollen_reachable</name>
      <anchorfile>structPollinator_1_1StandingFlowerFood.html</anchorfile>
      <anchor>a2057a9009e18e25d1a90de3f70f76131</anchor>
      <arglist></arglist>
    </member>
  </compound>
  <compound kind="struct">
    <name>Pollinator::SugarReceipt</name>
    <filename>structPollinator_1_1SugarReceipt.html</filename>
    <member kind="variable">
      <type>double</type>
      <name>short_term_added_j</name>
      <anchorfile>structPollinator_1_1SugarReceipt.html</anchorfile>
      <anchor>a2b0c2e8b5c6a7821d580ddbd08e0b1e1</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>double</type>
      <name>reserve_added_j</name>
      <anchorfile>structPollinator_1_1SugarReceipt.html</anchorfile>
      <anchor>a9021cb4fd1984786dbcfcc833036ab5c</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>double</type>
      <name>storage_loss_j</name>
      <anchorfile>structPollinator_1_1SugarReceipt.html</anchorfile>
      <anchor>a453ed289d14f7fa719f47f47a7bb5859</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>double</type>
      <name>unaccepted_j</name>
      <anchorfile>structPollinator_1_1SugarReceipt.html</anchorfile>
      <anchor>a51c28c47e8fbc54390e5048e3f1c24ec</anchor>
      <arglist></arglist>
    </member>
  </compound>
  <compound kind="struct">
    <name>Pollinator::TakenFlowerFood</name>
    <filename>structPollinator_1_1TakenFlowerFood.html</filename>
    <member kind="variable">
      <type>double</type>
      <name>quantity_removed</name>
      <anchorfile>structPollinator_1_1TakenFlowerFood.html</anchorfile>
      <anchor>a6001ae32792f2e1ac5a6bbb92f3791df</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>double</type>
      <name>nutrient_mg</name>
      <anchorfile>structPollinator_1_1TakenFlowerFood.html</anchorfile>
      <anchor>af6e4cfc9976a974dc905c64064e68a6c</anchor>
      <arglist></arglist>
    </member>
  </compound>
  <compound kind="class">
    <name>Pollinator_Adult</name>
    <filename>classPollinator__Adult.html</filename>
    <member kind="function">
      <type></type>
      <name>Pollinator_Adult</name>
      <anchorfile>classPollinator__Adult.html</anchorfile>
      <anchor>a703c2b841d81aed7d3675d7922bd2bda</anchor>
      <arglist>(int x, int y, Landscape *landscape, double mass_mg, TTypeOfPollinatorAdultState initial_state=TTypeOfPollinatorAdultState::toPAS_Initial)</arglist>
    </member>
    <member kind="function" virtualness="virtual">
      <type>virtual</type>
      <name>~Pollinator_Adult</name>
      <anchorfile>classPollinator__Adult.html</anchorfile>
      <anchor>a06ec8b23d481af60ae67cc32186b5d8b</anchor>
      <arglist>()=default</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>Step</name>
      <anchorfile>classPollinator__Adult.html</anchorfile>
      <anchor>a20378cfd8fb460dbae7d1a92a8a0bc92</anchor>
      <arglist>() override</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>BeginStep</name>
      <anchorfile>classPollinator__Adult.html</anchorfile>
      <anchor>a759b3c8b2360294a82bc316e732c480f</anchor>
      <arglist>() override</arglist>
    </member>
    <member kind="function">
      <type>bool</type>
      <name>OnFarmEvent</name>
      <anchorfile>classPollinator__Adult.html</anchorfile>
      <anchor>a6a8a6952950f0638c9e10f86b6bf8914</anchor>
      <arglist>(FarmToDo event) override</arglist>
    </member>
    <member kind="function">
      <type>double</type>
      <name>MassMilligrams</name>
      <anchorfile>classPollinator__Adult.html</anchorfile>
      <anchor>ac393b32dfb0465e52ae56529eba2d18c</anchor>
      <arglist>() const</arglist>
    </member>
    <member kind="function">
      <type>TTypeOfPollinatorAdultState</type>
      <name>CurrentAdultState</name>
      <anchorfile>classPollinator__Adult.html</anchorfile>
      <anchor>ac9da1abe8776642a7a175d11c8a0f51e</anchor>
      <arglist>() const</arglist>
    </member>
    <member kind="function">
      <type>double</type>
      <name>GutVolumeUl</name>
      <anchorfile>classPollinator__Adult.html</anchorfile>
      <anchor>aa75065a34660bd43bf493499188b758a</anchor>
      <arglist>() const</arglist>
    </member>
    <member kind="function">
      <type>double</type>
      <name>MaximumNectarUl</name>
      <anchorfile>classPollinator__Adult.html</anchorfile>
      <anchor>a40465f6686d204f852dadfdfe5b76a17</anchor>
      <arglist>() const</arglist>
    </member>
    <member kind="function">
      <type>double</type>
      <name>MaximumPollenUl</name>
      <anchorfile>classPollinator__Adult.html</anchorfile>
      <anchor>a46be347be92a30258fbefa91792f6726</anchor>
      <arglist>() const</arglist>
    </member>
    <member kind="function">
      <type>const Pollinator::GutContents &amp;</type>
      <name>GutContents</name>
      <anchorfile>classPollinator__Adult.html</anchorfile>
      <anchor>ab3fe8694e93744bbc2cb7efd0971347f</anchor>
      <arglist>() const</arglist>
    </member>
    <member kind="function">
      <type>const Pollinator::EnergyPools &amp;</type>
      <name>Energy</name>
      <anchorfile>classPollinator__Adult.html</anchorfile>
      <anchor>a2545ea312a0c51173408f9268e58c3d7</anchor>
      <arglist>() const</arglist>
    </member>
    <member kind="function">
      <type>const Pollinator::EnergyPools &amp;</type>
      <name>EnergyCapacities</name>
      <anchorfile>classPollinator__Adult.html</anchorfile>
      <anchor>a5977a3d53a24b176d1089db152d61695</anchor>
      <arglist>() const</arglist>
    </member>
    <member kind="function">
      <type>double</type>
      <name>CumulativeUnfundedEnergyJ</name>
      <anchorfile>classPollinator__Adult.html</anchorfile>
      <anchor>ac37d693124301ae180d456c7c2af4c5e</anchor>
      <arglist>() const</arglist>
    </member>
    <member kind="function">
      <type>bool</type>
      <name>EnergyDayOpen</name>
      <anchorfile>classPollinator__Adult.html</anchorfile>
      <anchor>a594ff5cbc650b381390f3c0a1989a06f</anchor>
      <arglist>() const</arglist>
    </member>
    <member kind="function">
      <type>const Pollinator::EnergyDayRecord &amp;</type>
      <name>EnergyDay</name>
      <anchorfile>classPollinator__Adult.html</anchorfile>
      <anchor>aa3fd1a04d1e601f05be19b6befe044a9</anchor>
      <arglist>() const</arglist>
    </member>
    <member kind="function">
      <type>double</type>
      <name>FlightPowerTodayW</name>
      <anchorfile>classPollinator__Adult.html</anchorfile>
      <anchor>a69bb64e4e1951d869507c3e64742b240</anchor>
      <arglist>() const</arglist>
    </member>
    <member kind="function">
      <type>double</type>
      <name>RestingPowerTodayW</name>
      <anchorfile>classPollinator__Adult.html</anchorfile>
      <anchor>a0aa4abc539d8ee0692f66450bf16faeb</anchor>
      <arglist>() const</arglist>
    </member>
    <member kind="function">
      <type>double</type>
      <name>ActiveSecondsToday</name>
      <anchorfile>classPollinator__Adult.html</anchorfile>
      <anchor>aa091005434b462c733f6a2094dbb74ec</anchor>
      <arglist>() const</arglist>
    </member>
    <member kind="function">
      <type>double</type>
      <name>ActiveSecondsRemaining</name>
      <anchorfile>classPollinator__Adult.html</anchorfile>
      <anchor>a710559ad47e3ed7264af4e958358b4eb</anchor>
      <arglist>() const</arglist>
    </member>
    <member kind="function">
      <type>double</type>
      <name>FlightSecondsToday</name>
      <anchorfile>classPollinator__Adult.html</anchorfile>
      <anchor>a2c17000818454eb0342138ad49fd7728</anchor>
      <arglist>() const</arglist>
    </member>
    <member kind="function" static="yes">
      <type>static void</type>
      <name>LoadSpeciesTKTDParameters</name>
      <anchorfile>classPollinator__Adult.html</anchorfile>
      <anchor>addc5774ade12a9d19da985b5a686e033</anchor>
      <arglist>(const Pollinator::PesticideParameters &amp;p, const char *species)</arglist>
    </member>
    <member kind="function" protection="protected" virtualness="virtual">
      <type>virtual TTypeOfPollinatorAdultState</type>
      <name>st_Initial</name>
      <anchorfile>classPollinator__Adult.html</anchorfile>
      <anchor>a5b25e8b609534c8c01ded8602f43db4a</anchor>
      <arglist>()</arglist>
    </member>
    <member kind="function" protection="protected" virtualness="virtual">
      <type>virtual TTypeOfPollinatorAdultState</type>
      <name>st_Overwinter</name>
      <anchorfile>classPollinator__Adult.html</anchorfile>
      <anchor>adc699049393b98844592a33dfb5d2712</anchor>
      <arglist>()</arglist>
    </member>
    <member kind="function" protection="protected" virtualness="pure">
      <type>virtual TTypeOfPollinatorAdultState</type>
      <name>st_Develop</name>
      <anchorfile>classPollinator__Adult.html</anchorfile>
      <anchor>aaa05dce58633f95006c50453542f6bcd</anchor>
      <arglist>()=0</arglist>
    </member>
    <member kind="function" protection="protected" virtualness="pure">
      <type>virtual TTypeOfPollinatorAdultState</type>
      <name>st_Forage</name>
      <anchorfile>classPollinator__Adult.html</anchorfile>
      <anchor>a451cb97c2569ea82b41ee39dbfe74b82</anchor>
      <arglist>()=0</arglist>
    </member>
    <member kind="function" protection="protected" virtualness="virtual">
      <type>virtual TTypeOfPollinatorAdultState</type>
      <name>st_Lay</name>
      <anchorfile>classPollinator__Adult.html</anchorfile>
      <anchor>af8a39951d9cfe70f01a8ae78eca70347</anchor>
      <arglist>()</arglist>
    </member>
    <member kind="function" protection="protected" virtualness="pure">
      <type>virtual TTypeOfPollinatorAdultState</type>
      <name>st_Reproduce</name>
      <anchorfile>classPollinator__Adult.html</anchorfile>
      <anchor>a8303143b022302b721ca4d99f2ee7b76</anchor>
      <arglist>()=0</arglist>
    </member>
    <member kind="function" protection="protected" virtualness="virtual">
      <type>virtual void</type>
      <name>st_Dying</name>
      <anchorfile>classPollinator__Adult.html</anchorfile>
      <anchor>a8b9f78165b0fe82262244be0b1517692</anchor>
      <arglist>()</arglist>
    </member>
    <member kind="function" protection="protected">
      <type>void</type>
      <name>FinishStep</name>
      <anchorfile>classPollinator__Adult.html</anchorfile>
      <anchor>aa5e01a8f2616f35489411f5d2a3bf998</anchor>
      <arglist>()</arglist>
    </member>
    <member kind="function" protection="protected">
      <type>void</type>
      <name>OpenGut</name>
      <anchorfile>classPollinator__Adult.html</anchorfile>
      <anchor>acb26b261890f2e6c9885b8ab8ca3fcc7</anchor>
      <arglist>(double gut_volume_ul, const Pollinator::EnergyParameters &amp;energy_parameters)</arglist>
    </member>
    <member kind="function" protection="protected">
      <type>const Pollinator::EnergyParameters &amp;</type>
      <name>SpeciesEnergyParameters</name>
      <anchorfile>classPollinator__Adult.html</anchorfile>
      <anchor>acf51e1ec6751ba566c76de2c9966f850</anchor>
      <arglist>() const</arglist>
    </member>
    <member kind="function" protection="protected">
      <type>double</type>
      <name>NectarTurnoverUlPerSecond</name>
      <anchorfile>classPollinator__Adult.html</anchorfile>
      <anchor>a3e7913bb72352c549794a03023b0ca04</anchor>
      <arglist>() const</arglist>
    </member>
    <member kind="function" protection="protected">
      <type>double</type>
      <name>PollenTurnoverUlPerSecond</name>
      <anchorfile>classPollinator__Adult.html</anchorfile>
      <anchor>a7e16e85baa1864099eb5dd7b7090b6f1</anchor>
      <arglist>() const</arglist>
    </member>
    <member kind="function" protection="protected">
      <type>Pollinator::GutContents</type>
      <name>GutPassage</name>
      <anchorfile>classPollinator__Adult.html</anchorfile>
      <anchor>a045a5e678f24053da25713af3bd97bc5</anchor>
      <arglist>(double seconds) const</arglist>
    </member>
    <member kind="function" protection="protected">
      <type>Pollinator::GutContents</type>
      <name>GutRoom</name>
      <anchorfile>classPollinator__Adult.html</anchorfile>
      <anchor>aab90832200d7e9178ef3f44f3c9db692</anchor>
      <arglist>(double seconds) const</arglist>
    </member>
    <member kind="function" protection="protected">
      <type>double</type>
      <name>NectarEnergyJ</name>
      <anchorfile>classPollinator__Adult.html</anchorfile>
      <anchor>a3b03f3ef553745450c68b395c4145e68</anchor>
      <arglist>(double nectar_ul) const</arglist>
    </member>
    <member kind="function" protection="protected">
      <type>void</type>
      <name>OpenEnergyPools</name>
      <anchorfile>classPollinator__Adult.html</anchorfile>
      <anchor>a59e5d7758a97afc8927b669d3dbb45f4</anchor>
      <arglist>(const Pollinator::EnergyPools &amp;capacities, const Pollinator::EnergyPools &amp;initial)</arglist>
    </member>
    <member kind="function" protection="protected">
      <type>void</type>
      <name>OpenEnergyDay</name>
      <anchorfile>classPollinator__Adult.html</anchorfile>
      <anchor>ac1cc2033bd5eb5b483c23050c0c9cebe</anchor>
      <arglist>(double flight_power_w, double resting_power_w)</arglist>
    </member>
    <member kind="function" protection="protected">
      <type>double</type>
      <name>EnergySecondsRemaining</name>
      <anchorfile>classPollinator__Adult.html</anchorfile>
      <anchor>a1666dd7e91b803c09ea4f41511e9fc01</anchor>
      <arglist>() const</arglist>
    </member>
    <member kind="function" protection="protected">
      <type>double</type>
      <name>EnergyToRefillJ</name>
      <anchorfile>classPollinator__Adult.html</anchorfile>
      <anchor>a2c4a8a04bdc64893a9c31028a5613953</anchor>
      <arglist>() const</arglist>
    </member>
    <member kind="function" protection="protected">
      <type>double</type>
      <name>NectarDemandUl</name>
      <anchorfile>classPollinator__Adult.html</anchorfile>
      <anchor>abb65386ac138bf79ad6822a32f914c1a</anchor>
      <arglist>(double seconds) const</arglist>
    </member>
    <member kind="function" protection="protected">
      <type>Pollinator::PatchResidence</type>
      <name>FeedInPatch</name>
      <anchorfile>classPollinator__Adult.html</anchorfile>
      <anchor>a1d64ea899577130ee3675edc6f117034</anchor>
      <arglist>(double seconds, Pollinator::GutContents available)</arglist>
    </member>
    <member kind="function" protection="protected">
      <type>bool</type>
      <name>FundFlight</name>
      <anchorfile>classPollinator__Adult.html</anchorfile>
      <anchor>a06922a8ee0a02c9f2e3bbe9131305937</anchor>
      <arglist>(double seconds)</arglist>
    </member>
    <member kind="function" protection="protected">
      <type>double</type>
      <name>EnergyAvailableJ</name>
      <anchorfile>classPollinator__Adult.html</anchorfile>
      <anchor>a0628de6124f9ca198cbfa963ee3428e8</anchor>
      <arglist>() const</arglist>
    </member>
    <member kind="function" protection="protected">
      <type>double</type>
      <name>SurvivalReserveJ</name>
      <anchorfile>classPollinator__Adult.html</anchorfile>
      <anchor>a6c1c8c826e95d9537ec62462a0f1a94c</anchor>
      <arglist>() const</arglist>
    </member>
    <member kind="function" protection="protected">
      <type>void</type>
      <name>OpenActiveTime</name>
      <anchorfile>classPollinator__Adult.html</anchorfile>
      <anchor>af9e226c78db1eb4b48fe038a6e8d6807</anchor>
      <arglist>(double seconds)</arglist>
    </member>
    <member kind="function" protection="protected">
      <type>void</type>
      <name>UseActiveSeconds</name>
      <anchorfile>classPollinator__Adult.html</anchorfile>
      <anchor>aeb7c18583f0cd8391dff20aa58b62d8d</anchor>
      <arglist>(double seconds)</arglist>
    </member>
    <member kind="function" protection="protected">
      <type>bool</type>
      <name>FundTimedFlight</name>
      <anchorfile>classPollinator__Adult.html</anchorfile>
      <anchor>a188f7b7ffe4cfc3a466f23ce752cd841</anchor>
      <arglist>(double seconds)</arglist>
    </member>
    <member kind="function" protection="protected">
      <type>bool</type>
      <name>LayingTripAffordable</name>
      <anchorfile>classPollinator__Adult.html</anchorfile>
      <anchor>acad68524b2b29275d8929d2adcfa8718</anchor>
      <arglist>(double flight_seconds) const</arglist>
    </member>
    <member kind="function" protection="protected">
      <type>void</type>
      <name>ChargeEggEnergy</name>
      <anchorfile>classPollinator__Adult.html</anchorfile>
      <anchor>a37429caf86477f3a85b046a6613e92b2</anchor>
      <arglist>(int eggs)</arglist>
    </member>
    <member kind="function" protection="protected">
      <type>const Pollinator::EnergyDayRecord &amp;</type>
      <name>CloseEnergyDay</name>
      <anchorfile>classPollinator__Adult.html</anchorfile>
      <anchor>aea301d0808337364973a3d042a71419d</anchor>
      <arglist>()</arglist>
    </member>
    <member kind="function" protection="protected">
      <type>bool</type>
      <name>DeficitToleranceExceeded</name>
      <anchorfile>classPollinator__Adult.html</anchorfile>
      <anchor>a416bd396b2ea9c01937e5716fe6123d0</anchor>
      <arglist>() const</arglist>
    </member>
    <member kind="function" protection="protected">
      <type>double</type>
      <name>TakePassedPollenUl</name>
      <anchorfile>classPollinator__Adult.html</anchorfile>
      <anchor>a512f55ab9fb212845ecc69c9d688548c</anchor>
      <arglist>()</arglist>
    </member>
    <member kind="function" protection="protected" virtualness="pure">
      <type>virtual const Pollinator::PesticideParameters &amp;</type>
      <name>SpeciesPesticideParameters</name>
      <anchorfile>classPollinator__Adult.html</anchorfile>
      <anchor>a2ee96a51a829508af6e746f05c11e273</anchor>
      <arglist>() const =0</arglist>
    </member>
    <member kind="function" protection="protected">
      <type>void</type>
      <name>PesticideExposureAtFeedingSite</name>
      <anchorfile>classPollinator__Adult.html</anchorfile>
      <anchor>ab65a1062f6b40e00f5a28e071c2e56c8</anchor>
      <arglist>(int x, int y, double nectar_sugar_mg, double pollen_mg=0.0)</arglist>
    </member>
    <member kind="function" protection="protected">
      <type>bool</type>
      <name>PesticideKillsToday</name>
      <anchorfile>classPollinator__Adult.html</anchorfile>
      <anchor>a3243931c363a5c02a9d57a7eda9f7b20</anchor>
      <arglist>()</arglist>
    </member>
    <member kind="function" protection="protected" virtualness="virtual">
      <type>virtual void</type>
      <name>RecordPesticideDeath</name>
      <anchorfile>classPollinator__Adult.html</anchorfile>
      <anchor>a8fe36164696271b5acd3e46519ea0e18</anchor>
      <arglist>()</arglist>
    </member>
    <member kind="function" protection="protected" virtualness="virtual">
      <type>virtual void</type>
      <name>PesticideActiveHoursToday</name>
      <anchorfile>classPollinator__Adult.html</anchorfile>
      <anchor>a6cbe726755e3bcf8b1792b215b2fbfde</anchor>
      <arglist>(bool a_hours[24]) const</arglist>
    </member>
    <member kind="function" protection="protected" static="yes">
      <type>static bool</type>
      <name>PesticideEngineOn</name>
      <anchorfile>classPollinator__Adult.html</anchorfile>
      <anchor>a9c8fadadb171b95fb26865f5d146915f</anchor>
      <arglist>()</arglist>
    </member>
    <member kind="variable" protection="protected">
      <type>TTypeOfPollinatorAdultState</type>
      <name>m_CurrentAdultState</name>
      <anchorfile>classPollinator__Adult.html</anchorfile>
      <anchor>af4b40c786e504bb17e99326c5f75d683</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" protection="protected">
      <type>double</type>
      <name>m_MassMilligrams</name>
      <anchorfile>classPollinator__Adult.html</anchorfile>
      <anchor>adcd440878393e3e74ed591e14187f197</anchor>
      <arglist></arglist>
    </member>
    <member kind="function" protection="private">
      <type>Pollinator::SugarReceipt</type>
      <name>CreditAssimilatedJ</name>
      <anchorfile>classPollinator__Adult.html</anchorfile>
      <anchor>af2f2b8203cb1923c0a050aa1c5425efa</anchor>
      <arglist>(double assimilated_j)</arglist>
    </member>
    <member kind="function" protection="private">
      <type>double</type>
      <name>MobiliseReserveJ</name>
      <anchorfile>classPollinator__Adult.html</anchorfile>
      <anchor>ab56a71d9d5b604f13e5002ea95d9d04f</anchor>
      <arglist>(double requested_j)</arglist>
    </member>
    <member kind="function" protection="private">
      <type>Pollinator::EnergyCharge</type>
      <name>ChargeJ</name>
      <anchorfile>classPollinator__Adult.html</anchorfile>
      <anchor>ac3f2489aa2be084b75c5c8a3164ae369</anchor>
      <arglist>(double required_j)</arglist>
    </member>
    <member kind="function" protection="private">
      <type>double</type>
      <name>ExpectedNetEnergyCostJ</name>
      <anchorfile>classPollinator__Adult.html</anchorfile>
      <anchor>a5f999677629a1eb873061ad7bf6ddec7</anchor>
      <arglist>(double seconds, bool flying) const</arglist>
    </member>
    <member kind="function" protection="private">
      <type>void</type>
      <name>AdvanceEnergyInterval</name>
      <anchorfile>classPollinator__Adult.html</anchorfile>
      <anchor>a489c1fc75e396a3f56c47aae9845f31e</anchor>
      <arglist>(double seconds, bool flying)</arglist>
    </member>
    <member kind="function" protection="private">
      <type>void</type>
      <name>PayEnergySeconds</name>
      <anchorfile>classPollinator__Adult.html</anchorfile>
      <anchor>a3a4740814e65520f1d8471d3f3a5ad95</anchor>
      <arglist>(double seconds, bool flying)</arglist>
    </member>
    <member kind="function" protection="private">
      <type>Pollinator::GutContents</type>
      <name>FeedGut</name>
      <anchorfile>classPollinator__Adult.html</anchorfile>
      <anchor>a298f60beea13a0e1e4fe0ed932780988</anchor>
      <arglist>(Pollinator::GutContents offered)</arglist>
    </member>
    <member kind="function" protection="private">
      <type>Pollinator::EnergyDaySnapshot</type>
      <name>SaveEnergyDay</name>
      <anchorfile>classPollinator__Adult.html</anchorfile>
      <anchor>aa029c1ba76e6fb34c6073a594de01cd6</anchor>
      <arglist>() const</arglist>
    </member>
    <member kind="function" protection="private">
      <type>void</type>
      <name>RestoreEnergyDay</name>
      <anchorfile>classPollinator__Adult.html</anchorfile>
      <anchor>a3aa00e20669b87b6787a335f9e7bdace</anchor>
      <arglist>(const Pollinator::EnergyDaySnapshot &amp;snapshot)</arglist>
    </member>
    <member kind="function" protection="private">
      <type>void</type>
      <name>TakePesticideContact</name>
      <anchorfile>classPollinator__Adult.html</anchorfile>
      <anchor>a7027818d012b7ff940a7877b793981f4</anchor>
      <arglist>(int x, int y)</arglist>
    </member>
    <member kind="function" protection="private">
      <type>void</type>
      <name>TakePesticideWithFood</name>
      <anchorfile>classPollinator__Adult.html</anchorfile>
      <anchor>a45489a1a0b098a4a29a28c79d3ecb08f</anchor>
      <arglist>(int x, int y, double nectar_sugar_mg, double pollen_mg)</arglist>
    </member>
    <member kind="function" protection="private">
      <type>void</type>
      <name>DieOfPesticide</name>
      <anchorfile>classPollinator__Adult.html</anchorfile>
      <anchor>a2003599a6b3e0675e7d3d700653e9ac7</anchor>
      <arglist>()</arglist>
    </member>
    <member kind="function" protection="private">
      <type>void</type>
      <name>TakeTopicalOverspray</name>
      <anchorfile>classPollinator__Adult.html</anchorfile>
      <anchor>aed9a194620669326f6c8888e0449bf3d</anchor>
      <arglist>(int x, int y)</arglist>
    </member>
    <member kind="variable" protection="private">
      <type>const Pollinator::EnergyParameters *</type>
      <name>m_SpeciesEnergyParameters</name>
      <anchorfile>classPollinator__Adult.html</anchorfile>
      <anchor>a84f7940f4872f01a3fcb60509709649d</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" protection="private">
      <type>double</type>
      <name>m_GutVolumeUl</name>
      <anchorfile>classPollinator__Adult.html</anchorfile>
      <anchor>a9d1c83d5d587518f5e08113bd915d2a4</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" protection="private">
      <type>double</type>
      <name>m_MaximumNectarUl</name>
      <anchorfile>classPollinator__Adult.html</anchorfile>
      <anchor>af8c9df0ba64f4ea119821504e257478d</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" protection="private">
      <type>double</type>
      <name>m_MaximumPollenUl</name>
      <anchorfile>classPollinator__Adult.html</anchorfile>
      <anchor>a949f8735fc6d7e5253ef9fe3bce21f50</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" protection="private">
      <type>Pollinator::GutContents</type>
      <name>m_Gut</name>
      <anchorfile>classPollinator__Adult.html</anchorfile>
      <anchor>a42caeb99b6e7765af8f6273f971af60c</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" protection="private">
      <type>double</type>
      <name>m_PollenPassedUl</name>
      <anchorfile>classPollinator__Adult.html</anchorfile>
      <anchor>ae4f3fdeb2b12db6f1a331e7ba53789c3</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" protection="private">
      <type>Pollinator::EnergyPools</type>
      <name>m_EnergyCapacities</name>
      <anchorfile>classPollinator__Adult.html</anchorfile>
      <anchor>a314d6e49300860341788e713bf0553d0</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" protection="private">
      <type>Pollinator::EnergyPools</type>
      <name>m_Energy</name>
      <anchorfile>classPollinator__Adult.html</anchorfile>
      <anchor>a9157cbd5c2f6f0a63fa0174ae47e3934</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" protection="private">
      <type>double</type>
      <name>m_SecondsUsedToday</name>
      <anchorfile>classPollinator__Adult.html</anchorfile>
      <anchor>af6791d619c589f1587d204fc8128c06f</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" protection="private">
      <type>double</type>
      <name>m_FlightPowerTodayW</name>
      <anchorfile>classPollinator__Adult.html</anchorfile>
      <anchor>ac0b968d5e969689d4f4e0927037d764a</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" protection="private">
      <type>double</type>
      <name>m_RestingPowerTodayW</name>
      <anchorfile>classPollinator__Adult.html</anchorfile>
      <anchor>a618d1f0c6e27f6db5393778bc5395b38</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" protection="private">
      <type>bool</type>
      <name>m_EnergyDayOpen</name>
      <anchorfile>classPollinator__Adult.html</anchorfile>
      <anchor>ade874bd910f7e40abbd31e12161725c8</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" protection="private">
      <type>Pollinator::EnergyDayRecord</type>
      <name>m_EnergyDay</name>
      <anchorfile>classPollinator__Adult.html</anchorfile>
      <anchor>ac4ebfb1c00c2fdf2ebc345f32163d0ac</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" protection="private">
      <type>double</type>
      <name>m_CumulativeUnfundedEnergyJ</name>
      <anchorfile>classPollinator__Adult.html</anchorfile>
      <anchor>a32038deb2e5a6ce27d4b17b5f5f65aec</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" protection="private">
      <type>double</type>
      <name>m_ActiveSecondsToday</name>
      <anchorfile>classPollinator__Adult.html</anchorfile>
      <anchor>a3c0b2ea0d2b894ee255430b355fbc61a</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" protection="private">
      <type>double</type>
      <name>m_ActiveSecondsUsedToday</name>
      <anchorfile>classPollinator__Adult.html</anchorfile>
      <anchor>aebb7152d198c454a5e545c7341c88d1c</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" protection="private">
      <type>double</type>
      <name>m_FlightSecondsToday</name>
      <anchorfile>classPollinator__Adult.html</anchorfile>
      <anchor>aad35c6dcb44ae4c722203dc395b51865</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" protection="private">
      <type>bool</type>
      <name>m_PesticideActiveHours</name>
      <anchorfile>classPollinator__Adult.html</anchorfile>
      <anchor>ad714eb709cc508668602af113b6aaa09</anchor>
      <arglist>[24]</arglist>
    </member>
    <member kind="variable" protection="private">
      <type>long</type>
      <name>m_TopicalCheckDay</name>
      <anchorfile>classPollinator__Adult.html</anchorfile>
      <anchor>ac3a7ca019cf63b1132ed1692470c684e</anchor>
      <arglist></arglist>
    </member>
  </compound>
  <compound kind="class">
    <name>PopulationCouplings::NoctuaHostAdapter</name>
    <filename>classPopulationCouplings_1_1NoctuaHostAdapter.html</filename>
    <member kind="function">
      <type></type>
      <name>NoctuaHostAdapter</name>
      <anchorfile>classPopulationCouplings_1_1NoctuaHostAdapter.html</anchorfile>
      <anchor>a79792aba3b71a1623657fdf323c6f154</anchor>
      <arglist>(Noctua_Population_Manager &amp;hosts)</arglist>
    </member>
    <member kind="function">
      <type>std::optional&lt; Parasitoids::HostView &gt;</type>
      <name>Find</name>
      <anchorfile>classPopulationCouplings_1_1NoctuaHostAdapter.html</anchorfile>
      <anchor>adadc85f6a7f07efa7d1a4a89aa3289fa</anchor>
      <arglist>(Parasitoids::HostId id) const override</arglist>
    </member>
    <member kind="function">
      <type>std::vector&lt; Parasitoids::HostView &gt;</type>
      <name>Snapshot</name>
      <anchorfile>classPopulationCouplings_1_1NoctuaHostAdapter.html</anchorfile>
      <anchor>ae709d98c67f67d8a54098f80e71cc4b7</anchor>
      <arglist>() const override</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>RecordAcceptedAttack</name>
      <anchorfile>classPopulationCouplings_1_1NoctuaHostAdapter.html</anchorfile>
      <anchor>a0d63b3eeccf6aea856dc61cb56102c75</anchor>
      <arglist>(Parasitoids::HostId id) override</arglist>
    </member>
    <member kind="function">
      <type>std::optional&lt; Parasitoids::HostBoundaryCompletion &gt;</type>
      <name>TakeBoundaryCompletion</name>
      <anchorfile>classPopulationCouplings_1_1NoctuaHostAdapter.html</anchorfile>
      <anchor>af0972e8bb9860eb1bd1fbbc9b51bb37b</anchor>
      <arglist>(Parasitoids::HostId id) override</arglist>
    </member>
    <member kind="function">
      <type>bool</type>
      <name>KillForEmergence</name>
      <anchorfile>classPopulationCouplings_1_1NoctuaHostAdapter.html</anchorfile>
      <anchor>afd5d102713bfbf573c2d921d70194425</anchor>
      <arglist>(Parasitoids::HostId id) override</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>SetDevelopmentMultiplier</name>
      <anchorfile>classPopulationCouplings_1_1NoctuaHostAdapter.html</anchorfile>
      <anchor>a42c1cb0623a3784935582e83ec981b10</anchor>
      <arglist>(Parasitoids::HostId id, int effectiveDay, double multiplier) override</arglist>
    </member>
    <member kind="variable" protection="private">
      <type>Noctua_Population_Manager &amp;</type>
      <name>m_Hosts</name>
      <anchorfile>classPopulationCouplings_1_1NoctuaHostAdapter.html</anchorfile>
      <anchor>a27b3441f6e73290191af8ff5a2b137b9</anchor>
      <arglist></arglist>
    </member>
  </compound>
  <compound kind="class">
    <name>PopulationCouplings::NoctuaParasitoidComposition</name>
    <filename>classPopulationCouplings_1_1NoctuaParasitoidComposition.html</filename>
    <member kind="function">
      <type></type>
      <name>NoctuaParasitoidComposition</name>
      <anchorfile>classPopulationCouplings_1_1NoctuaParasitoidComposition.html</anchorfile>
      <anchor>a3c5735e6920e52372e518a641f980532</anchor>
      <arglist>(Landscape *landscape, PopulationManagerList &amp;registry)</arglist>
    </member>
    <member kind="function">
      <type></type>
      <name>~NoctuaParasitoidComposition</name>
      <anchorfile>classPopulationCouplings_1_1NoctuaParasitoidComposition.html</anchorfile>
      <anchor>aebb03b0ff9a77c410605c42bcc39e983</anchor>
      <arglist>()</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>FoundIfDue</name>
      <anchorfile>classPopulationCouplings_1_1NoctuaParasitoidComposition.html</anchorfile>
      <anchor>a56370081e97be3cde269f82dc775ef61</anchor>
      <arglist>(int runDay)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>OpenDailyTrace</name>
      <anchorfile>classPopulationCouplings_1_1NoctuaParasitoidComposition.html</anchorfile>
      <anchor>aa9b0486d967f57f9432a3422256efca4</anchor>
      <arglist>()</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>WriteDailyTrace</name>
      <anchorfile>classPopulationCouplings_1_1NoctuaParasitoidComposition.html</anchorfile>
      <anchor>a2aca96a2a5e2fcda8eed1b1cdb86cbcc</anchor>
      <arglist>(int runDay)</arglist>
    </member>
    <member kind="function">
      <type></type>
      <name>NoctuaParasitoidComposition</name>
      <anchorfile>classPopulationCouplings_1_1NoctuaParasitoidComposition.html</anchorfile>
      <anchor>a381cb16973da710d7bc083c5cd7bbb86</anchor>
      <arglist>(const NoctuaParasitoidComposition &amp;)=delete</arglist>
    </member>
    <member kind="function">
      <type>NoctuaParasitoidComposition &amp;</type>
      <name>operator=</name>
      <anchorfile>classPopulationCouplings_1_1NoctuaParasitoidComposition.html</anchorfile>
      <anchor>aa454a3dddac02e065e199894c6b732eb</anchor>
      <arglist>(const NoctuaParasitoidComposition &amp;)=delete</arglist>
    </member>
    <member kind="function">
      <type>Noctua_Population_Manager &amp;</type>
      <name>Hosts</name>
      <anchorfile>classPopulationCouplings_1_1NoctuaParasitoidComposition.html</anchorfile>
      <anchor>ac5cab44e91752cfbb78dfb1aa9bf41b0</anchor>
      <arglist>() const</arglist>
    </member>
    <member kind="function">
      <type>std::shared_ptr&lt; Noctua_Population_Manager &gt;</type>
      <name>HostsShared</name>
      <anchorfile>classPopulationCouplings_1_1NoctuaParasitoidComposition.html</anchorfile>
      <anchor>ab91ee95907e2beca5f756f5037027775</anchor>
      <arglist>() const</arglist>
    </member>
    <member kind="function">
      <type>Parasitoid_Population_Manager &amp;</type>
      <name>Parasitoid</name>
      <anchorfile>classPopulationCouplings_1_1NoctuaParasitoidComposition.html</anchorfile>
      <anchor>a633e83428d7068ef405982a409011b0c</anchor>
      <arglist>() const</arglist>
    </member>
    <member kind="variable" protection="private">
      <type>PopulationManagerList &amp;</type>
      <name>m_Registry</name>
      <anchorfile>classPopulationCouplings_1_1NoctuaParasitoidComposition.html</anchorfile>
      <anchor>a2c27dda9916bb9a76d4e7cb85b738d0a</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" protection="private">
      <type>std::shared_ptr&lt; Noctua_Population_Manager &gt;</type>
      <name>m_Hosts</name>
      <anchorfile>classPopulationCouplings_1_1NoctuaParasitoidComposition.html</anchorfile>
      <anchor>ab8d8e6d8842c9685dd5dd37ff47b5dcc</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" protection="private">
      <type>std::unique_ptr&lt; NoctuaHostAdapter &gt;</type>
      <name>m_HostAdapter</name>
      <anchorfile>classPopulationCouplings_1_1NoctuaParasitoidComposition.html</anchorfile>
      <anchor>aa4119765cf2c6086320360146d238880</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" protection="private">
      <type>std::shared_ptr&lt; Parasitoid_Population_Manager &gt;</type>
      <name>m_Parasitoids</name>
      <anchorfile>classPopulationCouplings_1_1NoctuaParasitoidComposition.html</anchorfile>
      <anchor>a074c7b1e6418ce765b75b13d8e694021</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" protection="private">
      <type>std::unique_ptr&lt; ParasitoidDailyTrace &gt;</type>
      <name>m_Trace</name>
      <anchorfile>classPopulationCouplings_1_1NoctuaParasitoidComposition.html</anchorfile>
      <anchor>a7c7ac3d2beaa4b02c3da5ba52fcc093f</anchor>
      <arglist></arglist>
    </member>
  </compound>
  <compound kind="struct">
    <name>struct_Noctua</name>
    <filename>structstruct__Noctua.html</filename>
    <member kind="variable">
      <type>int</type>
      <name>x</name>
      <anchorfile>structstruct__Noctua.html</anchorfile>
      <anchor>aa571b2172b3c3c0df0a03a12440f959d</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>int</type>
      <name>y</name>
      <anchorfile>structstruct__Noctua.html</anchorfile>
      <anchor>a893ba07c504c1efc9a338177af8b7605</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>double</type>
      <name>progress</name>
      <anchorfile>structstruct__Noctua.html</anchorfile>
      <anchor>a8e74761a9e6c030028f8af0ea9e1dbab</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>int</type>
      <name>count</name>
      <anchorfile>structstruct__Noctua.html</anchorfile>
      <anchor>ad34704538e40d109e13f52b503c84fd1</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>Noctua::LarvalDevelopmentState</type>
      <name>larva</name>
      <anchorfile>structstruct__Noctua.html</anchorfile>
      <anchor>a55056628c0a6b4137c2897f97ae0ed4f</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>bool</type>
      <name>step_done</name>
      <anchorfile>structstruct__Noctua.html</anchorfile>
      <anchor>ab3dbafc7626ed0996145b8c7f573404f</anchor>
      <arglist></arglist>
    </member>
  </compound>
  <compound kind="struct">
    <name>ThermalPerformanceParameters</name>
    <filename>structThermalPerformanceParameters.html</filename>
    <member kind="variable">
      <type>double</type>
      <name>optimum_rate</name>
      <anchorfile>structThermalPerformanceParameters.html</anchorfile>
      <anchor>a892620c27a1beb125ccde42ade96db14</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>double</type>
      <name>minimum_temperature</name>
      <anchorfile>structThermalPerformanceParameters.html</anchorfile>
      <anchor>aa6511a7fe47b0c986db36e06c3f84741</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>double</type>
      <name>optimum_temperature</name>
      <anchorfile>structThermalPerformanceParameters.html</anchorfile>
      <anchor>ad66f64cc025f95e41e70310ff12ba907</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>double</type>
      <name>maximum_temperature</name>
      <anchorfile>structThermalPerformanceParameters.html</anchorfile>
      <anchor>ade4e61a0d4805b34abf10ceca510396d</anchor>
      <arglist></arglist>
    </member>
  </compound>
  <compound kind="namespace">
    <name>ActivityEligibility</name>
    <filename>namespaceActivityEligibility.html</filename>
    <namespace>ActivityEligibility::anonymous_namespace{ActivityEligibility.cpp}</namespace>
    <class kind="struct">ActivityEligibility::HourlyWeather</class>
    <class kind="struct">ActivityEligibility::Thresholds</class>
    <class kind="struct">ActivityEligibility::Result</class>
    <member kind="function">
      <type>Result</type>
      <name>AssessWindow</name>
      <anchorfile>namespaceActivityEligibility.html</anchorfile>
      <anchor>aef46e2056af999e9fafd0ebc190f0427</anchor>
      <arglist>(const std::array&lt; HourlyWeather, 24 &gt; &amp;weather, int start_hour, int end_hour, const Thresholds &amp;thresholds)</arglist>
    </member>
    <member kind="function">
      <type>Result</type>
      <name>AssessDiurnal</name>
      <anchorfile>namespaceActivityEligibility.html</anchorfile>
      <anchor>aaae43b1a92bfae16f998438f04864307</anchor>
      <arglist>(const std::array&lt; HourlyWeather, 24 &gt; &amp;weather, double sunrise_hours, double sunset_hours, const Thresholds &amp;thresholds)</arglist>
    </member>
    <member kind="function">
      <type>Result</type>
      <name>AssessNocturnal</name>
      <anchorfile>namespaceActivityEligibility.html</anchorfile>
      <anchor>af2396ff5e78b45889119d530bb0c2598</anchor>
      <arglist>(const std::array&lt; HourlyWeather, 24 &gt; &amp;weather, double sunrise_hours, double sunset_hours, const Thresholds &amp;thresholds)</arglist>
    </member>
  </compound>
  <compound kind="namespace">
    <name>ActivityEligibility::anonymous_namespace{ActivityEligibility.cpp}</name>
    <filename>namespaceActivityEligibility_1_1anonymous__namespace_02ActivityEligibility_8cpp_03.html</filename>
    <member kind="function">
      <type>bool</type>
      <name>HourEligible</name>
      <anchorfile>namespaceActivityEligibility_1_1anonymous__namespace_02ActivityEligibility_8cpp_03.html</anchorfile>
      <anchor>a6ad5dd163fc983533342fb8ff0184303</anchor>
      <arglist>(const HourlyWeather &amp;w, const Thresholds &amp;t)</arglist>
    </member>
    <member kind="function">
      <type>Result</type>
      <name>MakeResult</name>
      <anchorfile>namespaceActivityEligibility_1_1anonymous__namespace_02ActivityEligibility_8cpp_03.html</anchorfile>
      <anchor>a2d764cc0a8f409f187073c9ac2a88d76</anchor>
      <arglist>(double eligible, double total)</arglist>
    </member>
  </compound>
  <compound kind="namespace">
    <name>anonymous_namespace{Noctua.cpp}</name>
    <filename>namespaceanonymous__namespace_02Noctua_8cpp_03.html</filename>
    <member kind="function">
      <type>Noctua::MoistureSurvivalParameters</type>
      <name>MoistureFromArray</name>
      <anchorfile>namespaceanonymous__namespace_02Noctua_8cpp_03.html</anchorfile>
      <anchor>afe1bc0cfb3b9e9e5311b65dc463dea52</anchor>
      <arglist>(const std::vector&lt; double &gt; &amp;v)</arglist>
    </member>
    <member kind="function">
      <type>ThermalPerformanceParameters</type>
      <name>DevelopmentCurveFromArray</name>
      <anchorfile>namespaceanonymous__namespace_02Noctua_8cpp_03.html</anchorfile>
      <anchor>a6f496d803c6cf0e049fa512efe3f15ba</anchor>
      <arglist>(const std::vector&lt; double &gt; &amp;v, const char *key)</arglist>
    </member>
    <member kind="function">
      <type>Noctua::ThermalSurvivalParameters</type>
      <name>ThermalSurvivalFromArray</name>
      <anchorfile>namespaceanonymous__namespace_02Noctua_8cpp_03.html</anchorfile>
      <anchor>a9c583250f79ef1dec04b395169a997b4</anchor>
      <arglist>(const std::vector&lt; double &gt; &amp;v)</arglist>
    </member>
    <member kind="function">
      <type>std::vector&lt; bool &gt;</type>
      <name>MembershipFromList</name>
      <anchorfile>namespaceanonymous__namespace_02Noctua_8cpp_03.html</anchorfile>
      <anchor>ac6ffb4096c077a6c5c936ca8cbdabb51</anchor>
      <arglist>(const std::vector&lt; int &gt; &amp;codes, const int first, const int size, const char *key)</arglist>
    </member>
  </compound>
  <compound kind="namespace">
    <name>anonymous_namespace{NoctuaParasitoidComposition.cpp}</name>
    <filename>namespaceanonymous__namespace_02NoctuaParasitoidComposition_8cpp_03.html</filename>
    <member kind="function">
      <type>Parasitoids::ConfiguredParameters</type>
      <name>cfg_NoctuaParasitoid</name>
      <anchorfile>namespaceanonymous__namespace_02NoctuaParasitoidComposition_8cpp_03.html</anchorfile>
      <anchor>a50cba9f1023d6121e48b97c02b851a74</anchor>
      <arglist>(&quot;PARASITOID_NOCTUA_&quot;, 0, 5, 0.6, 15.0)</arglist>
    </member>
    <member kind="function">
      <type>CfgInt</type>
      <name>cfg_NoctuaParasitoidFounderDay</name>
      <anchorfile>namespaceanonymous__namespace_02NoctuaParasitoidComposition_8cpp_03.html</anchorfile>
      <anchor>ad5f1075d6573e5c367bbdaadc845515a</anchor>
      <arglist>(&quot;NOCTUA_PARASITOID_FOUNDER_DAY&quot;, CFG_CUSTOM, 260, 0, 100000)</arglist>
    </member>
    <member kind="function">
      <type>CfgFloat</type>
      <name>cfg_NoctuaParasitoidFounderFraction</name>
      <anchorfile>namespaceanonymous__namespace_02NoctuaParasitoidComposition_8cpp_03.html</anchorfile>
      <anchor>a08327fc966bcc75333bb015617d68316</anchor>
      <arglist>(&quot;NOCTUA_PARASITOID_FOUNDER_FRACTION&quot;, CFG_CUSTOM, 0.5, 0.0, 1.0)</arglist>
    </member>
  </compound>
  <compound kind="namespace">
    <name>anonymous_namespace{Pollinator_Adult.cpp}</name>
    <filename>namespaceanonymous__namespace_02Pollinator__Adult_8cpp_03.html</filename>
    <member kind="function">
      <type>void</type>
      <name>AssertValidPools</name>
      <anchorfile>namespaceanonymous__namespace_02Pollinator__Adult_8cpp_03.html</anchorfile>
      <anchor>a2c010038ddcc2047937c7b77e29c0dd3</anchor>
      <arglist>(const Pollinator::EnergyPools &amp;capacities, const Pollinator::EnergyPools &amp;pools)</arglist>
    </member>
  </compound>
  <compound kind="namespace">
    <name>Noctua</name>
    <filename>namespaceNoctua.html</filename>
    <namespace>Noctua::anonymous_namespace{Noctua.cpp}</namespace>
    <namespace>Noctua::anonymous_namespace{Noctua_Population_Manager.cpp}</namespace>
    <namespace>Noctua::Reference</namespace>
    <class kind="class">Noctua::AdultEggBudget</class>
    <class kind="struct">Noctua::AdultEnergy</class>
    <class kind="class">Noctua::AdultSchedule</class>
    <class kind="struct">Noctua::AdultScheduleDay</class>
    <class kind="struct">Noctua::AdultScheduleOutcome</class>
    <class kind="struct">Noctua::AdultScheduleParameters</class>
    <class kind="class">Noctua::AdultTiming</class>
    <class kind="struct">Noctua::AdultTimingDay</class>
    <class kind="struct">Noctua::AdultTimingOutcome</class>
    <class kind="struct">Noctua::AdultTimingParameters</class>
    <class kind="struct">Noctua::AdultTimingState</class>
    <class kind="struct">Noctua::DensityMortalityParameters</class>
    <class kind="struct">Noctua::EggMortalityParameters</class>
    <class kind="struct">Noctua::ImmatureMoistureParameters</class>
    <class kind="struct">Noctua::LarvalColdMortalityParameters</class>
    <class kind="struct">Noctua::LarvalDevelopmentState</class>
    <class kind="struct">Noctua::LifetimeEggDistribution</class>
    <class kind="struct">Noctua::MoistureExposure</class>
    <class kind="struct">Noctua::MoistureObservation</class>
    <class kind="struct">Noctua::MoistureSurvivalParameters</class>
    <class kind="struct">Noctua::PatchNectar</class>
    <class kind="struct">Noctua::PrepupalMoistureStrengths</class>
    <class kind="struct">Noctua::PupalMortalityParameters</class>
    <class kind="struct">Noctua::ScheduledEggBatch</class>
    <class kind="struct">Noctua::ThermalSurvivalParameters</class>
    <member kind="enumeration">
      <type></type>
      <name>LarvalStage</name>
      <anchorfile>namespaceNoctua.html</anchorfile>
      <anchor>a84732239dc11f6974fbd0bf4849391ea</anchor>
      <arglist></arglist>
      <enumvalue file="namespaceNoctua.html" anchor="a84732239dc11f6974fbd0bf4849391eaa7fb55ed0b7a30342ba6da306428cae04">First</enumvalue>
      <enumvalue file="namespaceNoctua.html" anchor="a84732239dc11f6974fbd0bf4849391eaac22cf8376b1893dcfcef0649fe1a7d87">Second</enumvalue>
      <enumvalue file="namespaceNoctua.html" anchor="a84732239dc11f6974fbd0bf4849391eaa168909c0b6f1dfbd48f679d47059c1d6">Third</enumvalue>
      <enumvalue file="namespaceNoctua.html" anchor="a84732239dc11f6974fbd0bf4849391eaa6e599f7a2a9186d391be4537f105be98">Fourth</enumvalue>
      <enumvalue file="namespaceNoctua.html" anchor="a84732239dc11f6974fbd0bf4849391eaa0abdfd715970bd0ef7d5574daa0e6d0b">Fifth</enumvalue>
      <enumvalue file="namespaceNoctua.html" anchor="a84732239dc11f6974fbd0bf4849391eaaccfb5154a8e3d8bc6fab7d8ef946d382">Sixth</enumvalue>
      <enumvalue file="namespaceNoctua.html" anchor="a84732239dc11f6974fbd0bf4849391eaa03c57e823ce494d0b269708fe4585adc">Seventh</enumvalue>
      <enumvalue file="namespaceNoctua.html" anchor="a84732239dc11f6974fbd0bf4849391eaa35f1c9dc0d054f4aa84eb7d535ba0652">Prepupa</enumvalue>
    </member>
    <member kind="enumeration">
      <type></type>
      <name>LarvalDevelopmentOutcome</name>
      <anchorfile>namespaceNoctua.html</anchorfile>
      <anchor>a2645786e6dd3a86a8976605565f6d61c</anchor>
      <arglist></arglist>
      <enumvalue file="namespaceNoctua.html" anchor="a2645786e6dd3a86a8976605565f6d61ca1bedc6fb14c15b2e99872ebdbc317bf2">Develop</enumvalue>
      <enumvalue file="namespaceNoctua.html" anchor="a2645786e6dd3a86a8976605565f6d61ca58d7f2d9a2ed3ad89d870838aa9ea034">AdvanceInstar</enumvalue>
      <enumvalue file="namespaceNoctua.html" anchor="a2645786e6dd3a86a8976605565f6d61cac090d1402adc23468e789aa9336f0729">EnterPrepupa</enumvalue>
    </member>
    <member kind="enumeration">
      <type></type>
      <name>DensityMortalityForm</name>
      <anchorfile>namespaceNoctua.html</anchorfile>
      <anchor>a85a10244f8173264fdcfb21f3adbc770</anchor>
      <arglist></arglist>
      <enumvalue file="namespaceNoctua.html" anchor="a85a10244f8173264fdcfb21f3adbc770a9e9b9c3d6bc578106d762497fa7bce5a">CappedProbability</enumvalue>
      <enumvalue file="namespaceNoctua.html" anchor="a85a10244f8173264fdcfb21f3adbc770ac1e19c09f700938f0ff7f1fd4722a3ac">Exponential</enumvalue>
      <enumvalue file="namespaceNoctua.html" anchor="a85a10244f8173264fdcfb21f3adbc770ac9634e65f9e2869f9fbe5a2263d61a0d">WithinDay</enumvalue>
    </member>
    <member kind="enumeration">
      <type></type>
      <name>WinterImmatureStage</name>
      <anchorfile>namespaceNoctua.html</anchorfile>
      <anchor>ac3a4fedb0f078cec8a4b014683cb3a92</anchor>
      <arglist></arglist>
      <enumvalue file="namespaceNoctua.html" anchor="ac3a4fedb0f078cec8a4b014683cb3a92af04ba3c635d301c987d90fc75c71775b">Egg</enumvalue>
      <enumvalue file="namespaceNoctua.html" anchor="ac3a4fedb0f078cec8a4b014683cb3a92acb9e3ad98bb39dbbd0eaeffb0dcc32a4">DevelopingLarva</enumvalue>
      <enumvalue file="namespaceNoctua.html" anchor="ac3a4fedb0f078cec8a4b014683cb3a92ad36aab5faff498178a5bf88c0cc59d98">ArrestedPrepupa</enumvalue>
      <enumvalue file="namespaceNoctua.html" anchor="ac3a4fedb0f078cec8a4b014683cb3a92aa6c84b2e11a7a8c00cf7f2705914af0a">Pupa</enumvalue>
    </member>
    <member kind="enumeration">
      <type></type>
      <name>CultivationTreatment</name>
      <anchorfile>namespaceNoctua.html</anchorfile>
      <anchor>a19e8dcb35a974690a335f856906527cf</anchor>
      <arglist></arglist>
      <enumvalue file="namespaceNoctua.html" anchor="a19e8dcb35a974690a335f856906527cfa15a97fadb20b2ccda7386ae741127f55">QualifyingCultivation</enumvalue>
      <enumvalue file="namespaceNoctua.html" anchor="a19e8dcb35a974690a335f856906527cfa621666d91ebf4ce8af89ffdfdbdc7f44">NoOperation</enumvalue>
      <enumvalue file="namespaceNoctua.html" anchor="a19e8dcb35a974690a335f856906527cfa4a3b76ab214699973b85cc072788ff7d">Unresolved</enumvalue>
    </member>
    <member kind="enumeration">
      <type></type>
      <name>AdultSex</name>
      <anchorfile>namespaceNoctua.html</anchorfile>
      <anchor>a4afca6ddf67c8f9a7cc1274415e9142e</anchor>
      <arglist></arglist>
      <enumvalue file="namespaceNoctua.html" anchor="a4afca6ddf67c8f9a7cc1274415e9142ea63889cfb9d3cbe05d1bd2be5cc9953fd">Male</enumvalue>
      <enumvalue file="namespaceNoctua.html" anchor="a4afca6ddf67c8f9a7cc1274415e9142eab719ce180ec7bd9641fece2f920f4817">Female</enumvalue>
    </member>
    <member kind="enumeration">
      <type></type>
      <name>AdultTimingDeath</name>
      <anchorfile>namespaceNoctua.html</anchorfile>
      <anchor>add1025e05ee62102626ee02e816df0bb</anchor>
      <arglist></arglist>
      <enumvalue file="namespaceNoctua.html" anchor="add1025e05ee62102626ee02e816df0bba6adf97f83acf6453d4a6a4b1070f3754">None</enumvalue>
      <enumvalue file="namespaceNoctua.html" anchor="add1025e05ee62102626ee02e816df0bbaa9ded1e5ce5d75814730bb4caaf49419">Background</enumvalue>
      <enumvalue file="namespaceNoctua.html" anchor="add1025e05ee62102626ee02e816df0bbae86deb204e63a40d676a962d305e8575">ActiveLifespan</enumvalue>
    </member>
    <member kind="enumeration">
      <type></type>
      <name>MoistureExposureStatus</name>
      <anchorfile>namespaceNoctua.html</anchorfile>
      <anchor>a64144662081e3baf0ad113fe4651b294</anchor>
      <arglist></arglist>
      <enumvalue file="namespaceNoctua.html" anchor="a64144662081e3baf0ad113fe4651b294a78945de8de090e90045d299651a68a9b">Available</enumvalue>
      <enumvalue file="namespaceNoctua.html" anchor="a64144662081e3baf0ad113fe4651b294ab9f5c797ebbf55adccdd8539a65a0241">Disabled</enumvalue>
      <enumvalue file="namespaceNoctua.html" anchor="a64144662081e3baf0ad113fe4651b294a506719464fee7648ea0935d4de4f0499">UnsupportedLandscape</enumvalue>
      <enumvalue file="namespaceNoctua.html" anchor="a64144662081e3baf0ad113fe4651b294afcf0721951041c1ed5cefe39eb227dff">StartupYear</enumvalue>
      <enumvalue file="namespaceNoctua.html" anchor="a64144662081e3baf0ad113fe4651b294acac5dec97a0edc39cb313ce8418ac14f">MapUnavailable</enumvalue>
      <enumvalue file="namespaceNoctua.html" anchor="a64144662081e3baf0ad113fe4651b294a22ecf49ff6b7118ac6024ca2bcdb8e97">WeatherUnavailable</enumvalue>
      <enumvalue file="namespaceNoctua.html" anchor="a64144662081e3baf0ad113fe4651b294a1c894c0fe748cc597b27287bd258f1a8">InvalidWeather</enumvalue>
      <enumvalue file="namespaceNoctua.html" anchor="a64144662081e3baf0ad113fe4651b294a8f696df907039f12688c31df6139c37d">RasterUnavailable</enumvalue>
      <enumvalue file="namespaceNoctua.html" anchor="a64144662081e3baf0ad113fe4651b294aede5ac125efcaaf01349a94e2fd6e240">OutsideRaster</enumvalue>
      <enumvalue file="namespaceNoctua.html" anchor="a64144662081e3baf0ad113fe4651b294a9337b2d1451973033a115e90bf06a532">NonSoilLocation</enumvalue>
      <enumvalue file="namespaceNoctua.html" anchor="a64144662081e3baf0ad113fe4651b294a8a7b6999707e409ae13441a34f64dd91">NonSoilRasterCell</enumvalue>
      <enumvalue file="namespaceNoctua.html" anchor="a64144662081e3baf0ad113fe4651b294a866512dc73fe6b332847eac4fb000ba9">ZeroSentinel</enumvalue>
      <enumvalue file="namespaceNoctua.html" anchor="a64144662081e3baf0ad113fe4651b294abd73d2d661428a98ee6b62f9a81d118d">InvalidTheta</enumvalue>
      <enumvalue file="namespaceNoctua.html" anchor="a64144662081e3baf0ad113fe4651b294a7ab4a36775a467aa8f939f1a3ecdac0f">InvalidSuction</enumvalue>
    </member>
    <member kind="enumeration">
      <type></type>
      <name>MoistureNumericalBoundary</name>
      <anchorfile>namespaceNoctua.html</anchorfile>
      <anchor>a61793ccb04cfa5c08c34413d076d5ac7</anchor>
      <arglist></arglist>
      <enumvalue file="namespaceNoctua.html" anchor="a61793ccb04cfa5c08c34413d076d5ac7aebbcc9b3b8fc5c7d79d0126910b82a69">Interior</enumvalue>
      <enumvalue file="namespaceNoctua.html" anchor="a61793ccb04cfa5c08c34413d076d5ac7a3a910ef1fc8c42e0db58e17e45f0369d">WetLimit</enumvalue>
      <enumvalue file="namespaceNoctua.html" anchor="a61793ccb04cfa5c08c34413d076d5ac7a7f22ae1651793d39158be51a8812b094">DryLimit</enumvalue>
    </member>
    <member kind="function">
      <type>double</type>
      <name>EggDevelopmentIncrement</name>
      <anchorfile>namespaceNoctua.html</anchorfile>
      <anchor>a692bdf5b711956e3c10994ecc78cab9b</anchor>
      <arglist>(double temperature)</arglist>
    </member>
    <member kind="function">
      <type>double</type>
      <name>LarvalDevelopmentIncrement</name>
      <anchorfile>namespaceNoctua.html</anchorfile>
      <anchor>ad311e34c4859e9e055d7dda0532bd5d5</anchor>
      <arglist>(double temperature)</arglist>
    </member>
    <member kind="function">
      <type>double</type>
      <name>PupalDevelopmentIncrement</name>
      <anchorfile>namespaceNoctua.html</anchorfile>
      <anchor>a46bfcff8cbf289785fd42dabf7d7391f</anchor>
      <arglist>(double temperature)</arglist>
    </member>
    <member kind="function">
      <type>double</type>
      <name>SurplusDayFraction</name>
      <anchorfile>namespaceNoctua.html</anchorfile>
      <anchor>a51fafa3157a1ce646db36b4b2f50767c</anchor>
      <arglist>(double before, double after, double increment)</arglist>
    </member>
    <member kind="function">
      <type>double</type>
      <name>PrepupalDevelopmentIncrement</name>
      <anchorfile>namespaceNoctua.html</anchorfile>
      <anchor>a02668f2b1b312d4833f76251e7bc36b3</anchor>
      <arglist>(double temperature)</arglist>
    </member>
    <member kind="function">
      <type>bool</type>
      <name>AdvancePrepupalDevelopment</name>
      <anchorfile>namespaceNoctua.html</anchorfile>
      <anchor>aaba699b33941015ae903653f5d06724d</anchor>
      <arglist>(LarvalDevelopmentState &amp;state, double daily_increment)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>ValidateDevelopmentProgress</name>
      <anchorfile>namespaceNoctua.html</anchorfile>
      <anchor>ad6ccb90f6b219828fab49aeff489c5dc</anchor>
      <arglist>(double progress)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>ValidateLarvalDevelopmentState</name>
      <anchorfile>namespaceNoctua.html</anchorfile>
      <anchor>ab3010a57d76320570a8c99e2afd77a6d</anchor>
      <arglist>(const LarvalDevelopmentState &amp;state)</arglist>
    </member>
    <member kind="function">
      <type>bool</type>
      <name>AdvanceStageDevelopment</name>
      <anchorfile>namespaceNoctua.html</anchorfile>
      <anchor>aeacad5e9715a6cd83b186fb15868961c</anchor>
      <arglist>(double &amp;progress, double daily_increment)</arglist>
    </member>
    <member kind="function">
      <type>LarvalDevelopmentOutcome</type>
      <name>AdvanceLarvalDevelopment</name>
      <anchorfile>namespaceNoctua.html</anchorfile>
      <anchor>a36ff1ebaa9801aa5948f220851f13c0d</anchor>
      <arglist>(LarvalDevelopmentState &amp;state, double daily_increment)</arglist>
    </member>
    <member kind="function">
      <type>double</type>
      <name>DensityDailyMortalityProbability</name>
      <anchorfile>namespaceNoctua.html</anchorfile>
      <anchor>a9a1518acfa832e3aca8cb4e6265b0009</anchor>
      <arglist>(double individuals_per_100_square_metres, const DensityMortalityParameters &amp;parameters)</arglist>
    </member>
    <member kind="function">
      <type>double</type>
      <name>ThermalSurvivalFactor</name>
      <anchorfile>namespaceNoctua.html</anchorfile>
      <anchor>abec593313c77962a4e0ec7880de438ac</anchor>
      <arglist>(double temperature, const ThermalSurvivalParameters &amp;parameters)</arglist>
    </member>
    <member kind="function">
      <type>double</type>
      <name>EggThermalSurvivalFactor</name>
      <anchorfile>namespaceNoctua.html</anchorfile>
      <anchor>ac46914aa5fc55fbbce731fd61a448e13</anchor>
      <arglist>(double temperature)</arglist>
    </member>
    <member kind="function">
      <type>double</type>
      <name>LarvalThermalSurvivalFactor</name>
      <anchorfile>namespaceNoctua.html</anchorfile>
      <anchor>a66deec8bff5870299499f82f586f4771</anchor>
      <arglist>(double temperature)</arglist>
    </member>
    <member kind="function">
      <type>double</type>
      <name>EggDailyMortalityProbability</name>
      <anchorfile>namespaceNoctua.html</anchorfile>
      <anchor>a08e02117cf4e477af78b1622d78f4a07</anchor>
      <arglist>(double temperature, const EggMortalityParameters &amp;parameters)</arglist>
    </member>
    <member kind="function">
      <type>double</type>
      <name>CombineDailyMortalityWithSurvival</name>
      <anchorfile>namespaceNoctua.html</anchorfile>
      <anchor>a8031dfd50eec3f1a8be026f89d323ca8</anchor>
      <arglist>(double daily_mortality, double daily_survival_factor)</arglist>
    </member>
    <member kind="function">
      <type>double</type>
      <name>LarvalDailyMortalityProbability</name>
      <anchorfile>namespaceNoctua.html</anchorfile>
      <anchor>a977b90d089a52eb0a083e542c66e73ea</anchor>
      <arglist>(LarvalStage stage, double temperature, double individuals_per_100_square_metres, const DensityMortalityParameters &amp;parameters)</arglist>
    </member>
    <member kind="function">
      <type>bool</type>
      <name>MortalityOccurs</name>
      <anchorfile>namespaceNoctua.html</anchorfile>
      <anchor>a605a5c593c00a58760419b2458a1dd2a</anchor>
      <arglist>(double daily_probability, double unit_uniform_draw)</arglist>
    </member>
    <member kind="function">
      <type>int</type>
      <name>BinomialDraw</name>
      <anchorfile>namespaceNoctua.html</anchorfile>
      <anchor>affc433b24a90eedcd4d422ab213c7eae</anchor>
      <arglist>(int trials, double probability, double unit_uniform_draw)</arglist>
    </member>
    <member kind="function">
      <type>double</type>
      <name>LarvalColdPeriodMortalityProbability</name>
      <anchorfile>namespaceNoctua.html</anchorfile>
      <anchor>afe40e9e4892bea1ce244b548963e69e6</anchor>
      <arglist>(LarvalStage stage, double temperature, double individuals_per_100_square_metres, const DensityMortalityParameters &amp;density, const LarvalColdMortalityParameters &amp;cold)</arglist>
    </member>
    <member kind="function">
      <type>double</type>
      <name>PupalDailyMortalityProbability</name>
      <anchorfile>namespaceNoctua.html</anchorfile>
      <anchor>abe2fc24b62098320179ce37f01258d0e</anchor>
      <arglist>(double daily_mean_air_temperature, const PupalMortalityParameters &amp;parameters)</arglist>
    </member>
    <member kind="function">
      <type>WinterImmatureStage</type>
      <name>WinterStageForLarva</name>
      <anchorfile>namespaceNoctua.html</anchorfile>
      <anchor>a75aa584004fcbc6719d5113bd070abc0</anchor>
      <arglist>(LarvalStage stage)</arglist>
    </member>
    <member kind="function">
      <type>bool</type>
      <name>WinterOnsetMortalityOccurs</name>
      <anchorfile>namespaceNoctua.html</anchorfile>
      <anchor>a8b656a0cb882a81fbaf382941f4699ac</anchor>
      <arglist>(WinterImmatureStage stage, int day_in_year)</arglist>
    </member>
    <member kind="function">
      <type>MoistureSurvivalParameters</type>
      <name>PrepupalMoistureParameters</name>
      <anchorfile>namespaceNoctua.html</anchorfile>
      <anchor>a527bc82bab515127b8636db92ec41d94</anchor>
      <arglist>(const ImmatureMoistureParameters &amp;parameters)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>ValidateImmatureMoistureParameters</name>
      <anchorfile>namespaceNoctua.html</anchorfile>
      <anchor>a4d1333b06ac58c257b495939d9fd9e39</anchor>
      <arglist>(const ImmatureMoistureParameters &amp;parameters)</arglist>
    </member>
    <member kind="function">
      <type>std::optional&lt; double &gt;</type>
      <name>MoistureDailySurvivalFactor</name>
      <anchorfile>namespaceNoctua.html</anchorfile>
      <anchor>a6b69a8a312b3303f38ad55bff5c60e34</anchor>
      <arglist>(std::optional&lt; double &gt; suction_mpa, const MoistureSurvivalParameters &amp;parameters)</arglist>
    </member>
    <member kind="function">
      <type>CultivationTreatment</type>
      <name>ClassifyCultivationTreatment</name>
      <anchorfile>namespaceNoctua.html</anchorfile>
      <anchor>a008ed2b0e76e2d09ce7e7f0e4dfdf338</anchor>
      <arglist>(FarmToDo treatment)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>ValidateFemaleProbability</name>
      <anchorfile>namespaceNoctua.html</anchorfile>
      <anchor>a4c971b5770f5fb1b567482fb548aecc7</anchor>
      <arglist>(double female_probability)</arglist>
    </member>
    <member kind="function">
      <type>AdultSex</type>
      <name>AssignAdultSex</name>
      <anchorfile>namespaceNoctua.html</anchorfile>
      <anchor>a990dcb6cc79f2076ac2f31fbc2af07ec</anchor>
      <arglist>(double female_probability, double unit_draw)</arglist>
    </member>
    <member kind="function">
      <type>double</type>
      <name>AdultDaylengthHoursFromMinutes</name>
      <anchorfile>namespaceNoctua.html</anchorfile>
      <anchor>a24feea64dd3a0e3c14d271e6d2842f73</anchor>
      <arglist>(int minutes)</arglist>
    </member>
    <member kind="function">
      <type>double</type>
      <name>ReadAdultDaylengthHours</name>
      <anchorfile>namespaceNoctua.html</anchorfile>
      <anchor>a9df04da9eaeca84a0ab94cbb31948b25</anchor>
      <arglist>(Landscape &amp;landscape)</arglist>
    </member>
    <member kind="function">
      <type>LifetimeEggDistribution</type>
      <name>FormalLifetimeEggDistribution</name>
      <anchorfile>namespaceNoctua.html</anchorfile>
      <anchor>a11b1d9c0802fe2a4f40d2cc7a68cc449</anchor>
      <arglist>()</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>RebuildEggBatchPlanCounts</name>
      <anchorfile>namespaceNoctua.html</anchorfile>
      <anchor>a09ccd9f3d5ea13be54fe0e8317d267e8</anchor>
      <arglist>()</arglist>
    </member>
    <member kind="function">
      <type>int</type>
      <name>LifetimeEggsFromBetaFraction</name>
      <anchorfile>namespaceNoctua.html</anchorfile>
      <anchor>a209c82e84b0964607f0ca8d5edfc7c31</anchor>
      <arglist>(double beta_fraction)</arglist>
    </member>
    <member kind="function">
      <type>std::vector&lt; int &gt;</type>
      <name>FeasibleEggBatchCounts</name>
      <anchorfile>namespaceNoctua.html</anchorfile>
      <anchor>a36c92f28368554c8322d41c6df5102f0</anchor>
      <arglist>(int lifetime_eggs)</arglist>
    </member>
    <member kind="function">
      <type>std::uint64_t</type>
      <name>EggBatchPlanCount</name>
      <anchorfile>namespaceNoctua.html</anchorfile>
      <anchor>a9250acdf1d60f662946c91850d42cfbd</anchor>
      <arglist>(int lifetime_eggs, int batch_count)</arglist>
    </member>
    <member kind="function">
      <type>std::vector&lt; int &gt;</type>
      <name>EggBatchPlanFromRank</name>
      <anchorfile>namespaceNoctua.html</anchorfile>
      <anchor>a90f2f35a166f3d19544f3ef2c85b469c</anchor>
      <arglist>(int lifetime_eggs, int batch_count, std::uint64_t rank)</arglist>
    </member>
    <member kind="function">
      <type>std::vector&lt; int &gt;</type>
      <name>LayingBatchOffsets</name>
      <anchorfile>namespaceNoctua.html</anchorfile>
      <anchor>ac47cb60f4eec36e02df3c6c78ce89472</anchor>
      <arglist>(int batch_count, int window_days)</arglist>
    </member>
    <member kind="function">
      <type>double</type>
      <name>RestingPowerW</name>
      <anchorfile>namespaceNoctua.html</anchorfile>
      <anchor>a505b802b84bebfdb41eeceaf381b16d9</anchor>
      <arglist>(const AdultEnergy &amp;energy, double temperatureC)</arglist>
    </member>
    <member kind="function">
      <type>const char *</type>
      <name>MoistureExposureStatusName</name>
      <anchorfile>namespaceNoctua.html</anchorfile>
      <anchor>a8ce5de0d158b752678ff943b23c18409</anchor>
      <arglist>(MoistureExposureStatus status)</arglist>
    </member>
    <member kind="function">
      <type>MoistureExposure</type>
      <name>ReadMoistureExposure</name>
      <anchorfile>namespaceNoctua.html</anchorfile>
      <anchor>a55f5c6026f0ae8ec86d048caffa47162</anchor>
      <arglist>(Landscape &amp;landscape, int x, int y)</arglist>
    </member>
    <member kind="function">
      <type>const std::vector&lt; std::pair&lt; int, int &gt; &gt; &amp;</type>
      <name>WaterCellSearchOffsets</name>
      <anchorfile>namespaceNoctua.html</anchorfile>
      <anchor>a39948b97978955bf0e097ab3933bfebf</anchor>
      <arglist>()</arglist>
    </member>
    <member kind="function">
      <type>std::optional&lt; std::pair&lt; int, int &gt; &gt;</type>
      <name>NearestBlockWithValue</name>
      <anchorfile>namespaceNoctua.html</anchorfile>
      <anchor>aaba9a8e33965642b526b8386ed27afef</anchor>
      <arglist>(int x, int y, int width, int height, const std::function&lt; bool(int, int)&gt; &amp;has_value)</arglist>
    </member>
  </compound>
  <compound kind="namespace">
    <name>Noctua::anonymous_namespace{Noctua.cpp}</name>
    <filename>namespaceNoctua_1_1anonymous__namespace_02Noctua_8cpp_03.html</filename>
    <member kind="function">
      <type>double</type>
      <name>Increment</name>
      <anchorfile>namespaceNoctua_1_1anonymous__namespace_02Noctua_8cpp_03.html</anchorfile>
      <anchor>af8ee73eeb45eb304a492546576c3175a</anchor>
      <arglist>(const double temperature, const ThermalPerformanceParameters &amp;parameters, const double development_cutoff)</arglist>
    </member>
    <member kind="function">
      <type>double</type>
      <name>AccumulatedProgress</name>
      <anchorfile>namespaceNoctua_1_1anonymous__namespace_02Noctua_8cpp_03.html</anchorfile>
      <anchor>a052744d9e91dd945ccd8cde640047a97</anchor>
      <arglist>(const double progress, const double increment)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>Probability</name>
      <anchorfile>namespaceNoctua_1_1anonymous__namespace_02Noctua_8cpp_03.html</anchorfile>
      <anchor>abd9ab890aca63a6579787dd2b091ed28</anchor>
      <arglist>(double p)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>ValidateTotal</name>
      <anchorfile>namespaceNoctua_1_1anonymous__namespace_02Noctua_8cpp_03.html</anchorfile>
      <anchor>a85fca4d1c41f79aa1fada591ea54f483</anchor>
      <arglist>(int eggs)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>ValidateCount</name>
      <anchorfile>namespaceNoctua_1_1anonymous__namespace_02Noctua_8cpp_03.html</anchorfile>
      <anchor>a8dfc6cedb677cb204121d17f9130a0c4</anchor>
      <arglist>(int eggs, int count)</arglist>
    </member>
    <member kind="function">
      <type>const std::vector&lt; std::vector&lt; std::uint64_t &gt; &gt; &amp;</type>
      <name>Counts</name>
      <anchorfile>namespaceNoctua_1_1anonymous__namespace_02Noctua_8cpp_03.html</anchorfile>
      <anchor>a9b94195d876220fae372dbf5c2f3f471</anchor>
      <arglist>()</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>ValidateDayLength</name>
      <anchorfile>namespaceNoctua_1_1anonymous__namespace_02Noctua_8cpp_03.html</anchorfile>
      <anchor>abe30dd3953bab26f0c51d293e02b660b</anchor>
      <arglist>(double hours)</arglist>
    </member>
    <member kind="variable">
      <type>std::vector&lt; std::vector&lt; std::uint64_t &gt; &gt;</type>
      <name>PlanCounts</name>
      <anchorfile>namespaceNoctua_1_1anonymous__namespace_02Noctua_8cpp_03.html</anchorfile>
      <anchor>ae24ca86de997bc4cff43813dbc7b5b9e</anchor>
      <arglist></arglist>
    </member>
  </compound>
  <compound kind="namespace">
    <name>Noctua::anonymous_namespace{Noctua_Population_Manager.cpp}</name>
    <filename>namespaceNoctua_1_1anonymous__namespace_02Noctua__Population__Manager_8cpp_03.html</filename>
    <member kind="function">
      <type>MoistureExposure</type>
      <name>ReadMoistureExposureFrom</name>
      <anchorfile>namespaceNoctua_1_1anonymous__namespace_02Noctua__Population__Manager_8cpp_03.html</anchorfile>
      <anchor>a14f7a7799c26a64fd4480bc3cf4e42f9</anchor>
      <arglist>(Landscape &amp;source, int x, int y, bool enabled, int landscape_version)</arglist>
    </member>
  </compound>
  <compound kind="namespace">
    <name>Noctua::Reference</name>
    <filename>namespaceNoctua_1_1Reference.html</filename>
    <member kind="function">
      <type>bool</type>
      <name>IsHostElement</name>
      <anchorfile>namespaceNoctua_1_1Reference.html</anchorfile>
      <anchor>ae5f78ae866207ecba07d1924c1c599e1</anchor>
      <arglist>(TTypesOfLandscapeElement element)</arglist>
    </member>
  </compound>
  <compound kind="namespace">
    <name>Pollinator</name>
    <filename>namespacePollinator.html</filename>
    <namespace>Pollinator::anonymous_namespace{Pollinator_FlowerPatches.cpp}</namespace>
    <class kind="struct">Pollinator::ElementAccessPoint</class>
    <class kind="struct">Pollinator::EnergyCharge</class>
    <class kind="struct">Pollinator::EnergyDayRecord</class>
    <class kind="struct">Pollinator::EnergyDaySnapshot</class>
    <class kind="struct">Pollinator::EnergyParameters</class>
    <class kind="struct">Pollinator::EnergyPools</class>
    <class kind="class">Pollinator::FlowerPatchSupply</class>
    <class kind="struct">Pollinator::FoodPatch</class>
    <class kind="struct">Pollinator::FoodPatchCandidate</class>
    <class kind="class">Pollinator::FoodPatchCatalogue</class>
    <class kind="struct">Pollinator::FoodPatchSearchParameters</class>
    <class kind="struct">Pollinator::FoodPatchTarget</class>
    <class kind="struct">Pollinator::GutContents</class>
    <class kind="struct">Pollinator::ImmaturePesticideParameters</class>
    <class kind="class">Pollinator::ImmaturePesticideResponse</class>
    <class kind="struct">Pollinator::LocalFlowerResource</class>
    <class kind="struct">Pollinator::PatchLeavingParameters</class>
    <class kind="struct">Pollinator::PatchResidence</class>
    <class kind="struct">Pollinator::PesticideParameters</class>
    <class kind="struct">Pollinator::StandingFlowerFood</class>
    <class kind="struct">Pollinator::SugarReceipt</class>
    <class kind="struct">Pollinator::TakenFlowerFood</class>
    <member kind="enumeration">
      <type></type>
      <name>FlowerResourceKind</name>
      <anchorfile>namespacePollinator.html</anchorfile>
      <anchor>a621ae375a9ebcb2e0d250432d5a768d3</anchor>
      <arglist></arglist>
      <enumvalue file="namespacePollinator.html" anchor="a621ae375a9ebcb2e0d250432d5a768d3a6adf97f83acf6453d4a6a4b1070f3754">None</enumvalue>
      <enumvalue file="namespacePollinator.html" anchor="a621ae375a9ebcb2e0d250432d5a768d3aac0929d208f06bfdd278f98bcb856c7d">Nectar</enumvalue>
      <enumvalue file="namespacePollinator.html" anchor="a621ae375a9ebcb2e0d250432d5a768d3a164f5d18ed056b6981f70c1153a77401">Pollen</enumvalue>
    </member>
    <member kind="function">
      <type>double</type>
      <name>NectarEnergyJ</name>
      <anchorfile>namespacePollinator.html</anchorfile>
      <anchor>a5da23ad33eae907910501f5cbd852e3c</anchor>
      <arglist>(double nectar_ul, const EnergyParameters &amp;parameters)</arglist>
    </member>
    <member kind="function">
      <type>double</type>
      <name>NectarVolumeUl</name>
      <anchorfile>namespacePollinator.html</anchorfile>
      <anchor>a00a22cc29a2cb39879e66266cd04b2e2</anchor>
      <arglist>(double sugar_mg, const EnergyParameters &amp;parameters)</arglist>
    </member>
    <member kind="function">
      <type>double</type>
      <name>NectarSugarMg</name>
      <anchorfile>namespacePollinator.html</anchorfile>
      <anchor>a215449460ab1b65af583e0a3a324fada</anchor>
      <arglist>(double nectar_ul, const EnergyParameters &amp;parameters)</arglist>
    </member>
    <member kind="function">
      <type>double</type>
      <name>PatchLeavingProbability</name>
      <anchorfile>namespacePollinator.html</anchorfile>
      <anchor>a21d298f9509c48cb3c5f13080fbf9f1e</anchor>
      <arglist>(double hours_in_patch, double food_density_mg_per_m2, const PatchLeavingParameters &amp;parameters)</arglist>
    </member>
    <member kind="function">
      <type>double</type>
      <name>AvailableNutrientMass</name>
      <anchorfile>namespacePollinator.html</anchorfile>
      <anchor>aba3aefc01372da2b19ddb3684aa3bc91</anchor>
      <arglist>(LocalFlowerResource resource)</arglist>
    </member>
    <member kind="function">
      <type>ElementAccessPoint</type>
      <name>FindElementAccessPoint</name>
      <anchorfile>namespacePollinator.html</anchorfile>
      <anchor>a2c567ba4cf2cdb91868332fe4e084be0</anchor>
      <arglist>(Landscape *landscape, LE *element)</arglist>
    </member>
    <member kind="function">
      <type>double</type>
      <name>FoodPatchSelectionWeight</name>
      <anchorfile>namespacePollinator.html</anchorfile>
      <anchor>acd71e366118a3c019f3727eaeb88bda5</anchor>
      <arglist>(const FoodPatchCandidate &amp;candidate, const FoodPatchSearchParameters &amp;parameters)</arglist>
    </member>
    <member kind="function">
      <type>FoodPatchTarget</type>
      <name>SelectFoodPatchTarget</name>
      <anchorfile>namespacePollinator.html</anchorfile>
      <anchor>ab4dcb2fcc7fe1908b2622a6495db4bab</anchor>
      <arglist>(const std::vector&lt; FoodPatchCandidate &gt; &amp;candidates, const FoodPatchSearchParameters &amp;parameters, double unit_interval_draw)</arglist>
    </member>
    <member kind="function">
      <type>FoodPatchTarget</type>
      <name>SelectWeightedFoodPatchTarget</name>
      <anchorfile>namespacePollinator.html</anchorfile>
      <anchor>aab6ddc0a7c7768889532eb5ceec7b1f8</anchor>
      <arglist>(const std::vector&lt; FoodPatchCandidate &gt; &amp;candidates, const std::vector&lt; double &gt; &amp;weights, double unit_interval_draw)</arglist>
    </member>
    <member kind="function">
      <type>bool</type>
      <name>HasFoodPatchTarget</name>
      <anchorfile>namespacePollinator.html</anchorfile>
      <anchor>a8ea587e8737d6d82ef535957c1f77599</anchor>
      <arglist>(FoodPatchTarget target)</arglist>
    </member>
    <member kind="variable">
      <type>constexpr double</type>
      <name>EnergyStepSeconds</name>
      <anchorfile>namespacePollinator.html</anchorfile>
      <anchor>a4fc42635e3cf330827f626c4c922c590</anchor>
      <arglist></arglist>
    </member>
  </compound>
  <compound kind="namespace">
    <name>Pollinator::anonymous_namespace{Pollinator_FlowerPatches.cpp}</name>
    <filename>namespacePollinator_1_1anonymous__namespace_02Pollinator__FlowerPatches_8cpp_03.html</filename>
    <member kind="function">
      <type>int</type>
      <name>ShortestWrappedDelta</name>
      <anchorfile>namespacePollinator_1_1anonymous__namespace_02Pollinator__FlowerPatches_8cpp_03.html</anchorfile>
      <anchor>ac77c975858b97e4f6457154aa9a938e8</anchor>
      <arglist>(const int from, const int to, const int extent)</arglist>
    </member>
    <member kind="variable">
      <type>constexpr int</type>
      <name>FoodPatchIndexCellSize</name>
      <anchorfile>namespacePollinator_1_1anonymous__namespace_02Pollinator__FlowerPatches_8cpp_03.html</anchorfile>
      <anchor>a43c7bf324f2c7b2565d594bca5121e8e</anchor>
      <arglist></arglist>
    </member>
  </compound>
  <compound kind="namespace">
    <name>PopulationCouplings</name>
    <filename>namespacePopulationCouplings.html</filename>
    <namespace>PopulationCouplings::anonymous_namespace{NoctuaParasitoidComposition.cpp}</namespace>
    <class kind="class">PopulationCouplings::NoctuaHostAdapter</class>
    <class kind="class">PopulationCouplings::NoctuaParasitoidComposition</class>
    <member kind="function">
      <type>Parasitoids::Parameters</type>
      <name>NoctuaParasitoidParameters</name>
      <anchorfile>namespacePopulationCouplings.html</anchorfile>
      <anchor>a54d31acab8baf839053f18ffb1217a71</anchor>
      <arglist>()</arglist>
    </member>
  </compound>
  <compound kind="namespace">
    <name>PopulationCouplings::anonymous_namespace{NoctuaParasitoidComposition.cpp}</name>
    <filename>namespacePopulationCouplings_1_1anonymous__namespace_02NoctuaParasitoidComposition_8cpp_03.html</filename>
    <member kind="function">
      <type>Parasitoids::HostView</type>
      <name>Translate</name>
      <anchorfile>namespacePopulationCouplings_1_1anonymous__namespace_02NoctuaParasitoidComposition_8cpp_03.html</anchorfile>
      <anchor>a0bb86ac2cf1f5adefc46455e27a5e0b8</anchor>
      <arglist>(const Noctua_Population_Manager::HostView &amp;host)</arglist>
    </member>
  </compound>
  <compound kind="page">
    <name>noctua_parameters</name>
    <title>Parameter keys</title>
    <filename>noctua_parameters.html</filename>
    <docanchor file="noctua_parameters.html" title="docs/papers/noctua/doxygen/pages/noctua_parameters.md">md_docs_2papers_2noctua_2doxygen_2pages_2noctua__parameters</docanchor>
  </compound>
  <compound kind="page">
    <name>noctua_deviations</name>
    <title>Deviation register: Noctua rows</title>
    <filename>noctua_deviations.html</filename>
    <docanchor file="noctua_deviations.html" title="docs/papers/noctua/doxygen/pages/noctua_deviations.md">md_docs_2papers_2noctua_2doxygen_2pages_2noctua__deviations</docanchor>
    <docanchor file="noctua_deviations.html" title="NOC-01: Onset of winter, p. 21">noc_01</docanchor>
    <docanchor file="noctua_deviations.html" title="NOC-02: MinT, p. 21">noc_02</docanchor>
    <docanchor file="noctua_deviations.html" title="NOC-03: Table 3, p. 7 (Eq. 1, larvae)">noc_03</docanchor>
    <docanchor file="noctua_deviations.html" title="NOC-04: Eq. 8, larval coefficients, p. 20">noc_04</docanchor>
    <docanchor file="noctua_deviations.html" title="NOC-05: Eq. 7-8, larvae, pp. 19-20">noc_05</docanchor>
    <docanchor file="noctua_deviations.html" title="NOC-06: Instar timing, p. 7; growth to pupation, p. 8">noc_06</docanchor>
    <docanchor file="noctua_deviations.html" title="NOC-07: Vegetation removal, pp. 10, 21">noc_07</docanchor>
    <docanchor file="noctua_deviations.html" title="NOC-08: Eq. 7-8, prepupae, pp. 19-20">noc_08</docanchor>
    <docanchor file="noctua_deviations.html" title="NOC-09: Eq. 7-8, pupae, pp. 19-20">noc_09</docanchor>
    <docanchor file="noctua_deviations.html" title="NOC-10: Soil cultivation, p. 21">noc_10</docanchor>
    <docanchor file="noctua_deviations.html" title="NOC-11: Eq. 9, pp. 21-22">noc_11</docanchor>
    <docanchor file="noctua_deviations.html" title="NOC-12: Representation, p. 3">noc_12</docanchor>
    <docanchor file="noctua_deviations.html" title="NOC-13: Reproduction trigger, p. 12">noc_13</docanchor>
    <docanchor file="noctua_deviations.html" title="NOC-14: Start of reproduction, p. 12">noc_14</docanchor>
    <docanchor file="noctua_deviations.html" title="NOC-15: Adult lifespan and survival, pp. 12-13">noc_15</docanchor>
    <docanchor file="noctua_deviations.html" title="NOC-16: Weather and activity, p. 16">noc_16</docanchor>
    <docanchor file="noctua_deviations.html" title="NOC-17: Feeding and reserves, pp. 10-11">noc_17</docanchor>
    <docanchor file="noctua_deviations.html" title="NOC-18: Nectar foraging, p. 11">noc_18</docanchor>
    <docanchor file="noctua_deviations.html" title="NOC-19: Dispersal, p. 16">noc_19</docanchor>
    <docanchor file="noctua_deviations.html" title="NOC-20: Egg batches, p. 14">noc_20</docanchor>
    <docanchor file="noctua_deviations.html" title="NOC-21: Parasitoid, p. 17">noc_21</docanchor>
    <docanchor file="noctua_deviations.html" title="NOC-22: Oviposition habitat, p. 14">noc_22</docanchor>
    <docanchor file="noctua_deviations.html" title="NOC-23: Larval exposure, pp. 10, 18-19 (Eq. 4-6)">noc_23</docanchor>
    <docanchor file="noctua_deviations.html" title="NOC-27: Egg and pupal exposure, burden between stages, p. 18">noc_27</docanchor>
    <docanchor file="noctua_deviations.html" title="NOC-28: Pesticide body burden and response, pp. 18-19 (Eq. 4-6)">noc_28</docanchor>
    <docanchor file="noctua_deviations.html" title="NOC-29: Adult exposure routes, pp. 18-19 (Eq. 4-6)">noc_29</docanchor>
    <docanchor file="noctua_deviations.html" title="NOC-24: Egg thermal survival, p. 21 (Eq. 8)">noc_24</docanchor>
    <docanchor file="noctua_deviations.html" title="NOC-25: Density-dependent mortality, p. 17 (Eq. 3)">noc_25</docanchor>
    <docanchor file="noctua_deviations.html" title="NOC-26: Parasitoid founding, p. 17">noc_26</docanchor>
    <docanchor file="noctua_deviations.html" title="NOC-30: Development, Eq. 1 with Tables 3-4, p. 7">noc_30</docanchor>
    <docanchor file="noctua_deviations.html" title="NOC-31: Representation, p. 3; egg batches, p. 14">noc_31</docanchor>
    <docanchor file="noctua_deviations.html" title="NOC-32: Representation, p. 3; larvae, pp. 10, 16-17">noc_32</docanchor>
    <docanchor file="noctua_deviations.html" title="NOC-34: Parasitism, p. 17">noc_34</docanchor>
    <docanchor file="noctua_deviations.html" title="NOC-35: Summer diapause, pp. 8, 12">noc_35</docanchor>
    <docanchor file="noctua_deviations.html" title="NOC-36: Development, Eq. 1 with Tables 3-4, p. 7">noc_36</docanchor>
    <docanchor file="noctua_deviations.html" title="NOC-37: Summer diapause, pp. 8, 12">noc_37</docanchor>
    <docanchor file="noctua_deviations.html" title="NOC-38: Flight, p. 16; summer diapause, p. 8">noc_38</docanchor>
    <docanchor file="noctua_deviations.html" title="NOC-39: Growth to pupation, p. 8; overwintering, p. 10">noc_39</docanchor>
    <docanchor file="noctua_deviations.html" title="NOC-40: Flight, p. 16, and limitations (migration); summer diapause, p. 8">noc_40</docanchor>
    <docanchor file="noctua_deviations.html" title="NOC-41: Larval development, Eq. 1, p. 3 (one temperature response for the species)">noc_41</docanchor>
    <docanchor file="noctua_deviations.html" title="NOC-42: Adult emergence and flight start, pp. 8, 10, 16 (adults from June)">noc_42</docanchor>
    <docanchor file="noctua_deviations.html" title="NOC-43: Density-dependent mortality, p. 17 (Eq. 3)">noc_43</docanchor>
    <docanchor file="noctua_deviations.html" title="NOC-44: Density-dependent mortality, p. 17 (Eq. 3), and larval activity, p. 10">noc_44</docanchor>
    <docanchor file="noctua_deviations.html" title="NOC-45: Density-dependent mortality, p. 17 (Eq. 3)">noc_45</docanchor>
    <docanchor file="noctua_deviations.html" title="NOC-46: Stage transitions, pp. 7-8 (egg, larva and prepupa, pupa, adult)">noc_46</docanchor>
    <docanchor file="noctua_deviations.html" title="NOC-33: Adult food supply (flower resources)">noc_33</docanchor>
  </compound>
  <compound kind="dir">
    <name>core/code</name>
    <path>core/code/</path>
    <filename>dir_73ac34efb3bc9da5926111269f9921a7.html</filename>
    <dir>core/code/common</dir>
  </compound>
  <compound kind="dir">
    <name>core/code/common</name>
    <path>core/code/common/</path>
    <filename>dir_34135580afabe4acfbdccd003daabedd.html</filename>
    <file>ActivityEligibility.cpp</file>
    <file>ActivityEligibility.h</file>
    <file>DailyMortality.cpp</file>
    <file>DailyMortality.h</file>
    <file>ThermalPerformance.cpp</file>
    <file>ThermalPerformance.h</file>
  </compound>
  <compound kind="dir">
    <name>core</name>
    <path>core/</path>
    <filename>dir_4270bfced15e0e73154b13468c7c9ad9.html</filename>
    <dir>core/code</dir>
  </compound>
  <compound kind="dir">
    <name>docs</name>
    <path>docs/</path>
    <filename>dir_49e56c817e5e54854c35e136979f97ca.html</filename>
    <dir>docs/papers</dir>
  </compound>
  <compound kind="dir">
    <name>docs/papers/noctua/doxygen</name>
    <path>docs/papers/noctua/doxygen/</path>
    <filename>dir_c2836397e2178ea3a76beb36acf07c5d.html</filename>
    <dir>docs/papers/noctua/doxygen/pages</dir>
  </compound>
  <compound kind="dir">
    <name>Noctua</name>
    <path>Noctua/</path>
    <filename>dir_1c39b323ebba9d6523c70b9c585aa97c.html</filename>
    <file>Noctua.cpp</file>
    <file>Noctua.h</file>
    <file>Noctua_Population_Manager.cpp</file>
    <file>Noctua_Population_Manager.h</file>
  </compound>
  <compound kind="dir">
    <name>docs/papers/noctua</name>
    <path>docs/papers/noctua/</path>
    <filename>dir_7983f400c8d38ddf318a2165c4df8ee2.html</filename>
    <dir>docs/papers/noctua/doxygen</dir>
  </compound>
  <compound kind="dir">
    <name>docs/papers/noctua/doxygen/pages</name>
    <path>docs/papers/noctua/doxygen/pages/</path>
    <filename>dir_ff9f15a528038e0679f91844ddbb3f16.html</filename>
  </compound>
  <compound kind="dir">
    <name>docs/papers</name>
    <path>docs/papers/</path>
    <filename>dir_b622b00d35ee4a253b45f425188501c5.html</filename>
    <dir>docs/papers/noctua</dir>
  </compound>
  <compound kind="dir">
    <name>Pollinator</name>
    <path>Pollinator/</path>
    <filename>dir_d2baf741a4e14d28065eaa097e9d9669.html</filename>
    <file>Lepidoptera_Adult.cpp</file>
    <file>Lepidoptera_Adult.h</file>
    <file>Pollinator_Adult.cpp</file>
    <file>Pollinator_Adult.h</file>
    <file>Pollinator_FlowerPatches.cpp</file>
    <file>Pollinator_FlowerPatches.h</file>
    <file>Pollinator_ImmaturePesticide.cpp</file>
    <file>Pollinator_ImmaturePesticide.h</file>
  </compound>
  <compound kind="dir">
    <name>PopulationCouplings</name>
    <path>PopulationCouplings/</path>
    <filename>dir_ce9cbf3210f52a3b13ea8d3ff9e621f2.html</filename>
    <file>NoctuaParasitoidComposition.cpp</file>
    <file>NoctuaParasitoidComposition.h</file>
  </compound>
  <compound kind="page">
    <name>index</name>
    <title>MIDox implementation of the ALMaSS Noctua pronuba model</title>
    <filename>index.html</filename>
    <docanchor file="index.html" title="MIDox implementation of the ALMaSS Noctua pronuba model">mainpage</docanchor>
    <docanchor file="index.html">midox_citation</docanchor>
    <docanchor file="index.html">midox_release</docanchor>
    <docanchor file="index.html">midox_scope</docanchor>
    <docanchor file="index.html">midox_navigation</docanchor>
    <docanchor file="index.html">midox_schedule</docanchor>
    <docanchor file="index.html">midox_configuration</docanchor>
    <docanchor file="index.html">midox_conventions</docanchor>
    <docanchor file="index.html">midox_limitations</docanchor>
  </compound>
</tagfile>
