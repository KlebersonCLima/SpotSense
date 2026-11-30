# Gera 2-codigo/spotsense-codigo.zip com o código-fonte do projeto.
# Usa somente arquivos rastreados pelo git (ignora node_modules, .env, secrets.h etc.)
# e deixa de fora a própria pasta de entrega. Inclui as instruções desta pasta.

$ErrorActionPreference = 'Stop'
$pastaScript = $PSScriptRoot
$raiz = (Resolve-Path (Join-Path $pastaScript '..\..')).Path
$temp = Join-Path ([System.IO.Path]::GetTempPath()) ('spotsense-pacote-' + [guid]::NewGuid())
$destino = Join-Path $temp 'SpotSense'
$zip = Join-Path $pastaScript 'spotsense-codigo.zip'

Push-Location $raiz
try {
    $arquivos = git ls-files | Where-Object { $_ -notlike 'entregar-para-o-professor/*' }
    foreach ($arquivo in $arquivos) {
        if (-not (Test-Path -LiteralPath $arquivo)) { continue }
        $alvo = Join-Path $destino $arquivo
        New-Item -ItemType Directory -Force -Path (Split-Path $alvo) | Out-Null
        Copy-Item -LiteralPath $arquivo -Destination $alvo
    }
} finally {
    Pop-Location
}

Copy-Item (Join-Path $pastaScript 'INSTRUCOES-DE-EXECUCAO.md') $destino
Copy-Item (Join-Path $pastaScript 'ARQUITETURA-DOS-ARQUIVOS.md') $destino

# Garantia: nada sensível no pacote
$proibidos = Get-ChildItem -Path $destino -Recurse -Force -File |
    Where-Object { $_.Name -in @('secrets.h', '.env') -or $_.FullName -match '\\node_modules\\' }
if ($proibidos) {
    $proibidos | ForEach-Object { Write-Host "PROIBIDO NO PACOTE: $($_.FullName)" -ForegroundColor Red }
    throw 'Arquivos sensíveis encontrados. Pacote abortado.'
}

if (Test-Path $zip) { Remove-Item $zip -Force }
Compress-Archive -Path $destino -DestinationPath $zip
Remove-Item $temp -Recurse -Force

$tamanho = [math]::Round((Get-Item $zip).Length / 1MB, 2)
Write-Host "Pacote gerado: $zip ($tamanho MB)" -ForegroundColor Green
