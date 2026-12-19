# Run from a Windows checkout with the SDK and Launcher Kit paths set.
# Builds in src and creates the two player downloads in dist.
$ErrorActionPreference = 'Stop'
Set-StrictMode -Version Latest
Add-Type -AssemblyName System.IO.Compression

function Write-ModArchive {
    param([string]$Path, [string[]]$Files)
    $stream = [IO.MemoryStream]::new()
    try {
        $zip = [IO.Compression.ZipArchive]::new($stream, [IO.Compression.ZipArchiveMode]::Create, $true)
        try {
            foreach ($file in $Files) {
                $entry = $zip.CreateEntry([IO.Path]::GetFileName($file))
                $entry.LastWriteTime = [DateTimeOffset]::new(2000,1,1,0,0,0,[TimeSpan]::Zero)
                $bytes = [IO.File]::ReadAllBytes((Join-Path $PSScriptRoot $file))
                $output = $entry.Open()
                try { $output.Write($bytes, 0, $bytes.Length) }
                finally { $output.Dispose() }
            }
        }
        finally { $zip.Dispose() }
        [IO.File]::WriteAllBytes($Path, $stream.ToArray())
    }
    finally { $stream.Dispose() }
}

$meta = [xml][IO.File]::ReadAllText((Join-Path $PSScriptRoot 'ModInfo.xml'))
$version = [version]$meta.mod.version
$label = if ($version.Build -eq 0) { $version.ToString(2) } else { $version.ToString(3) }
$name = 'SporeExclusiveClickFix'
if ($meta.mod.unique -cne $name -or $meta.mod.prerequisite -cne "$name.dll") {
    throw 'Unexpected mod ID or DLL name in ModInfo.xml.'
}

& (Join-Path $PSScriptRoot 'src\build.cmd')
if ($LASTEXITCODE -ne 0) { throw 'Build or tests failed.' }
$dll = "src\$name.dll"
$binary = [Text.Encoding]::ASCII.GetString([IO.File]::ReadAllBytes((Join-Path $PSScriptRoot $dll)))
if (!$binary.Contains("ExclusiveClickFix $label loaded")) { throw 'Check the DLL version against ModInfo.xml.' }
if ($binary -match '(?i)[a-z]:[\\/]') { throw 'The release DLL contains an absolute build path.' }

$dist = Join-Path $PSScriptRoot 'dist'
[void][IO.Directory]::CreateDirectory($dist)
$package = Join-Path $dist "$name.sporemod"
$manual = Join-Path $dist "$name-v$label.zip"
$shared = @($dll, 'LICENSE', 'THIRD-PARTY-NOTICES.txt')
Write-ModArchive -Path $package -Files (@('ModInfo.xml') + $shared)
Write-ModArchive -Path $manual -Files ($shared + @('README.md', 'README.ru.md'))
$lines = foreach ($asset in @($package, $manual)) {
    $hash = (Get-FileHash -LiteralPath $asset -Algorithm SHA256).Hash.ToLowerInvariant()
    $hash + '  ' + [IO.Path]::GetFileName($asset)
}
[IO.File]::WriteAllLines((Join-Path $dist 'SHA256SUMS.txt'), [string[]]$lines, [Text.Encoding]::ASCII)
$lines
