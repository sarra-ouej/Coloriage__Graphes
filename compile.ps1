$ErrorActionPreference = "Stop"
gcc -O2 -Wall -Iinclude src\generate_graphs.c -o generate_graphs.exe
if ($LASTEXITCODE -ne 0) { throw "Compilation generate_graphs echouee" }
gcc -O2 -Wall -fopenmp -Iinclude src\greedy_seq.c src\graph.c "-Wl,--stack,16777216" -o greedy_seq.exe
if ($LASTEXITCODE -ne 0) { throw "Compilation greedy_seq echouee" }
gcc -O2 -Wall -fopenmp -Iinclude src\backtracking_seq.c src\graph.c "-Wl,--stack,16777216" -o backtracking_seq.exe
if ($LASTEXITCODE -ne 0) { throw "Compilation backtracking_seq echouee" }
gcc -O2 -Wall -fopenmp -Iinclude src\greedy_omp.c src\graph.c "-Wl,--stack,16777216" -o greedy_omp.exe
if ($LASTEXITCODE -ne 0) { throw "Compilation greedy_omp echouee" }
gcc -O2 -Wall -fopenmp -Iinclude src\backtracking_omp.c src\graph.c "-Wl,--stack,16777216" -o backtracking_omp.exe
if ($LASTEXITCODE -ne 0) { throw "Compilation backtracking_omp echouee" }
gcc -O2 -Wall -Iinclude src\generate_plots.c -o generate_plots.exe
if ($LASTEXITCODE -ne 0) { throw "Compilation generate_plots echouee" }
gcc -O2 -Wall src\gantt.c -o gantt.exe
if ($LASTEXITCODE -ne 0) { throw "Compilation gantt echouee" }
Write-Host "Compilation complete reussie." -ForegroundColor Green
