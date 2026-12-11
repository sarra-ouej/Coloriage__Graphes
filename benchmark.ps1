$ErrorActionPreference = "Stop"
New-Item -ItemType Directory -Force .\results | Out-Null

$graphs = @(5,10,20,50,100,300,500)
$threads = @(1,2,4,8)
$rows = [System.Collections.Generic.List[object]]::new()

function Invoke-Measure {
    param(
        [string]$Algorithm,
        [string]$Exe,
        [string]$Graph,
        [int]$N,
        [int]$P,
        [int]$Run,
        [int]$Repetitions
    )

    $env:OMP_NUM_THREADS = "$P"
    $output = & $Exe $Graph $Repetitions 2>&1
    $exitCode = $LASTEXITCODE
    $text = $output -join "`n"

    if ($exitCode -ne 0) {
        Write-Warning "$Algorithm ignore/echec sur n=$N (code $exitCode)"
        return
    }

    $timeMatch = [regex]::Match($text, 'TIME_SECONDS=([0-9.eE+-]+)')
    $colorMatch = [regex]::Match($text, 'Nombre de couleurs\s*:\s*(\d+)')
    $valid = $text -match 'Verification\s*:\s*VALIDE'
    if (-not $timeMatch.Success -or -not $colorMatch.Success) {
        Write-Warning "Sortie non reconnue pour $Algorithm n=$N"
        return
    }

    $rows.Add([pscustomobject]@{
        algorithm=$Algorithm
        graph_size=$N
        threads=$P
        run=$Run
        time_seconds=[double]::Parse($timeMatch.Groups[1].Value,[cultureinfo]::InvariantCulture)
        colors=[int]$colorMatch.Groups[1].Value
        valid=([string]$valid).ToLower()
    })
    Write-Host ("{0} n={1} p={2} run={3} time={4}s colors={5} valid={6}" -f
        $Algorithm,$N,$P,$Run,$timeMatch.Groups[1].Value,$colorMatch.Groups[1].Value,$valid)
}

foreach ($n in $graphs) {
    $graph = ".\graphs\graph_$n.txt"
    if (-not (Test-Path $graph)) { continue }

    # Les versions sequentielles et OpenMP de Greedy sont executees pour toutes les tailles.
    $greedyReps = if ($n -le 20) { 100 } elseif ($n -le 100) { 20 } else { 5 }
    for ($run=1; $run -le 3; $run++) {
        Invoke-Measure "Greedy_Sequential" ".\greedy_seq.exe" $graph $n 1 $run $greedyReps
        foreach ($p in $threads) {
            Invoke-Measure "Greedy_OpenMP" ".\greedy_omp.exe" $graph $n $p $run $greedyReps
        }
    }

    # Backtracking exact : reserve aux graphes de petite taille.
    if ($n -le 20) {
        for ($run=1; $run -le 3; $run++) {
            Invoke-Measure "Backtracking_Sequential" ".\backtracking_seq.exe" $graph $n 1 $run 1
            foreach ($p in $threads) {
                Invoke-Measure "Backtracking_OpenMP" ".\backtracking_omp.exe" $graph $n $p $run 1
            }
        }
    }
}

$rows | Export-Csv .\results\execution_times.csv -NoTypeInformation -Encoding UTF8

# Moyennes et indicateurs pour Greedy. La reference sequentielle est celle du meme graphe.
$summary = $rows | Group-Object algorithm,graph_size,threads | ForEach-Object {
    $items = $_.Group
    [pscustomobject]@{
        algorithm=$items[0].algorithm
        graph_size=$items[0].graph_size
        threads=$items[0].threads
        mean_time_seconds=($items | Measure-Object time_seconds -Average).Average
        valid=(@($items | Where-Object valid -ne "true").Count -eq 0)
    }
}
$summary | Export-Csv .\results\mean_times.csv -NoTypeInformation -Encoding UTF8

$speed = [System.Collections.Generic.List[object]]::new()
$eff = [System.Collections.Generic.List[object]]::new()
foreach ($n in $graphs) {
    $seq = $summary | Where-Object { $_.algorithm -eq "Greedy_Sequential" -and [int]$_.graph_size -eq $n } | Select-Object -First 1
    if (-not $seq -or [double]$seq.mean_time_seconds -le 0) { continue }
    foreach ($p in $threads) {
        $par = $summary | Where-Object { $_.algorithm -eq "Greedy_OpenMP" -and [int]$_.graph_size -eq $n -and [int]$_.threads -eq $p } | Select-Object -First 1
        if (-not $par -or [double]$par.mean_time_seconds -le 0) { continue }
        $s = [double]$seq.mean_time_seconds / [double]$par.mean_time_seconds
        $speed.Add([pscustomobject]@{graph_size=$n;threads=$p;speedup=$s})
        $eff.Add([pscustomobject]@{graph_size=$n;threads=$p;efficiency=($s/$p)})
    }
}
$speed | Export-Csv .\results\speedup.csv -NoTypeInformation -Encoding UTF8
$eff | Export-Csv .\results\efficiency.csv -NoTypeInformation -Encoding UTF8

Write-Host "`nBenchmark termine. CSV disponibles dans results/." -ForegroundColor Green
