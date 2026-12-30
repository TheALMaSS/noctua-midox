param(
    [Parameter(Mandatory=$true)][string]$RunDirectory,
    [string]$BaselineDirectory
)
$ErrorActionPreference = 'Stop'
$rows = @(Get-Content -LiteralPath (Join-Path $RunDirectory 'noctua-timing-results/daily.jsonl') | ForEach-Object { $_ | ConvertFrom-Json })
$spec = Get-Content -Raw -LiteralPath (Join-Path $RunDirectory 'noctua-timing-input.json') | ConvertFrom-Json
$summary = Get-Content -Raw -LiteralPath (Join-Path $RunDirectory 'noctua-timing-results/summary.json') | ConvertFrom-Json
$previousCounts = @(0L,0L,0L,0L)
if ($spec.founders.stage -notin @('ready_pupa','arrested_prepupa')) { throw 'Unknown founder stage' }
$deathTotals = @(0L,0L,0L,0L)
$capTotal = 0L
for ($i=0; $i -lt $rows.Count; ++$i) {
    $row = $rows[$i]
    if ($row.run_day -ne $i) { throw "Non-consecutive run day at $i" }
    if ($i -gt 0 -and $row.date -ne ($rows[$i-1].date+1)) { throw "Non-consecutive date at $i" }
    $counts = @($row.stage_counts_egg_larva_pupa_female)
    $removed = if ($null -ne $row.diagnostic_female_cap_removals) { [long]$row.diagnostic_female_cap_removals } else { 0L }
    if ($removed -lt 0) { throw 'Negative cap removals' }
    if ($null -ne $spec.adult_female_cap -and $counts[3] -gt $spec.adult_female_cap) { throw 'Female cap exceeded' }
    $capTotal += $removed
    $instars = @($row.larval_instars_1_to_7_then_prepupa)
    if ($counts.Count -ne 4 -or $instars.Count -ne 8) { throw "Wrong census shape at $i" }
    if (($instars | Measure-Object -Sum).Sum -ne $counts[1]) { throw "Instar imbalance at $i" }
    if ($row.first_batch_eggs + $row.later_batch_eggs -ne $row.eggs_laid) { throw "Laying imbalance at $i" }
    $founders = if ($i -eq $spec.founders.run_day) { $spec.founders.count } else { 0 }
    $larvalFounders = if ($spec.founders.stage -eq 'arrested_prepupa') { $founders } else { 0 }
    $pupalFounders = $founders - $larvalFounders
    $expected = @(
        ($previousCounts[0]+$row.eggs_laid-$row.hatch_events-$counts[0]),
        ($previousCounts[1]+$larvalFounders+$row.hatch_events-$row.pupation_events-$counts[1]),
        ($previousCounts[2]+$pupalFounders+$row.pupation_events-$row.female_emergences-$row.omitted_male_emergences-$counts[2]),
        ($previousCounts[3]+$row.female_emergences-$removed-$counts[3])
    )
    for ($stage=0; $stage -lt 4; ++$stage) {
        if ($expected[$stage] -lt 0 -or $expected[$stage] -ne $row.deaths_by_balance_egg_larva_pupa_female[$stage]) {
            throw "Stage balance mismatch at day $i stage $stage"
        }
        $deathTotals[$stage] += $expected[$stage]
    }
    $previousCounts=$counts
}
if ($summary.status -eq 'complete') {
    if ($rows.Count -ne $spec.days -or $summary.completed_days -ne $spec.days) { throw 'Completion mismatch' }
} elseif ($summary.status -eq 'stopped_population_cap') {
    if ($summary.recorded_days -ne $rows.Count -or ($previousCounts | Measure-Object -Sum).Sum -le $spec.population_cap) {
        throw 'Cap-stop mismatch'
    }
} else { throw "Unexpected summary status: $($summary.status)" }
if ($null -ne $summary.diagnostic_female_cap_removals -and $summary.diagnostic_female_cap_removals -ne $capTotal) { throw 'Cap removal total mismatch' }
if ($BaselineDirectory) {
    $baseline = @(Get-Content -LiteralPath (Join-Path $BaselineDirectory 'noctua-timing-results/daily.jsonl') | ForEach-Object { $_ | ConvertFrom-Json })
    if ($baseline.Count -ne $rows.Count) { throw 'Baseline length differs' }
    for ($i=0; $i -lt $rows.Count; ++$i) {
        foreach ($property in $baseline[$i].PSObject.Properties) {
            $old = ConvertTo-Json -InputObject $property.Value -Compress -Depth 12
            $new = ConvertTo-Json -InputObject $rows[$i].($property.Name) -Compress -Depth 12
            if ($old -cne $new) { throw "Baseline changed at day $i field $($property.Name)" }
        }
    }
}
[pscustomobject]@{
    status=$summary.status; rows=$rows.Count; deaths_egg_larva_pupa_female=$deathTotals
    diagnostic_female_cap_removals=$capTotal
    eggs_laid=($rows | Measure-Object eggs_laid -Sum).Sum
    first_laying_events=($rows | Measure-Object first_laying_events -Sum).Sum
    later_laying_events=($rows | Measure-Object later_laying_events -Sum).Sum
    female_emergences=($rows | Measure-Object female_emergences -Sum).Sum
    omitted_male_emergences=($rows | Measure-Object omitted_male_emergences -Sum).Sum
    final_stage_counts=$previousCounts
    baseline_compared=[bool]$BaselineDirectory
} | ConvertTo-Json -Depth 5
