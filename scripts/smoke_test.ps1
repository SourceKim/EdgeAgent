# EdgeAgent smoke test (Windows / PowerShell)
# Usage: powershell -ExecutionPolicy Bypass -File scripts\smoke_test.ps1
# Exits with code 0 when all cases pass, 1 otherwise.

$ErrorActionPreference = "Stop"

$repoRoot = Split-Path -Parent $PSScriptRoot
$buildDir = Join-Path $repoRoot "build"

# Locate edgeagent_cli.exe (path differs between single- and multi-config generators).
$exe = Get-ChildItem -Path $buildDir -Recurse -Filter "edgeagent_cli.exe" -ErrorAction SilentlyContinue |
    Select-Object -First 1

if (-not $exe) {
    Write-Host "FAIL: edgeagent_cli.exe not found under '$buildDir'. Build the project first:" -ForegroundColor Red
    Write-Host "  cmake -S . -B build"
    Write-Host "  cmake --build build"
    exit 1
}

# input line -> substring expected in the corresponding "Assistant:" reply
$cases = @(
    @{ Input = "hello";     Expected = "Hello, I am EdgeAgent." },
    @{ Input = "echo hi";   Expected = "hi" },
    @{ Input = "calc 1+2";  Expected = "3" },
    @{ Input = "calc 8/2";  Expected = "4" },
    @{ Input = "calc 1/0";  Expected = "Division by zero" },
    @{ Input = "calc abc";  Expected = "Invalid expression" }
)

$stdin = ($cases | ForEach-Object { $_.Input }) + "exit"
$output = $stdin | & $exe.FullName
$replies = @($output | Where-Object { $_ -match "Assistant:" } | ForEach-Object {
    ($_ -replace ".*Assistant:\s*", "").Trim()
})

if ($replies.Count -ne $cases.Count) {
    Write-Host "FAIL: expected $($cases.Count) replies, got $($replies.Count)." -ForegroundColor Red
    Write-Host "--- raw output ---"
    $output | ForEach-Object { Write-Host $_ }
    exit 1
}

$failed = 0
for ($i = 0; $i -lt $cases.Count; $i++) {
    $case = $cases[$i]
    $reply = $replies[$i]
    if ($reply.Contains($case.Expected)) {
        Write-Host ("PASS  {0,-12} -> {1}" -f $case.Input, $reply)
    } else {
        Write-Host ("FAIL  {0,-12} -> got '{1}', expected to contain '{2}'" -f $case.Input, $reply, $case.Expected) -ForegroundColor Red
        $failed++
    }
}

if ($failed -gt 0) {
    Write-Host "`nSmoke test FAILED: $failed/$($cases.Count) case(s)." -ForegroundColor Red
    exit 1
}

Write-Host "`nSmoke test PASSED: $($cases.Count)/$($cases.Count) cases."
exit 0
