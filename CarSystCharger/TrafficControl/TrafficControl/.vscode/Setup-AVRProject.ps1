# AVR Project Setup Script
# Копирует конфигурацию VS Code в новый AVR проект

param(
    [Parameter(Mandatory=$true)]
    [string]$TargetProjectPath,
    
    [Parameter(Mandatory=$false)]
    [string]$ProjectName,
    
    [Parameter(Mandatory=$false)]
    [string]$MCU = "atmega328pb"
)

$SourceVSCodePath = "$PSScriptRoot"
$TargetVSCodePath = Join-Path $TargetProjectPath ".vscode"

Write-Host "Копирование конфигурации VS Code в проект..." -ForegroundColor Green

# Создать папку .vscode если не существует
if (-not (Test-Path $TargetVSCodePath)) {
    New-Item -ItemType Directory -Path $TargetVSCodePath | Out-Null
}

# Копировать все файлы конфигурации
Copy-Item "$SourceVSCodePath\c_cpp_properties.json" -Destination $TargetVSCodePath -Force
Copy-Item "$SourceVSCodePath\settings.json" -Destination $TargetVSCodePath -Force
Copy-Item "$SourceVSCodePath\arduino_stubs.h" -Destination $TargetVSCodePath -Force
Copy-Item "$SourceVSCodePath\tasks.json" -Destination $TargetVSCodePath -Force

Write-Host "✅ Файлы скопированы!" -ForegroundColor Green

# Если указано имя проекта - заменить в tasks.json
if ($ProjectName) {
    Write-Host "Обновление имени проекта в tasks.json..." -ForegroundColor Yellow
    
    $tasksPath = Join-Path $TargetVSCodePath "tasks.json"
    $tasksContent = Get-Content $tasksPath -Raw
    $tasksContent = $tasksContent -replace "TrafficControl", $ProjectName
    Set-Content -Path $tasksPath -Value $tasksContent
    
    Write-Host "✅ Имя проекта обновлено: $ProjectName" -ForegroundColor Green
}

# Если указан другой MCU - заменить
if ($MCU -ne "atmega328pb") {
    Write-Host "Обновление микроконтроллера: $MCU..." -ForegroundColor Yellow
    
    # В tasks.json
    $tasksPath = Join-Path $TargetVSCodePath "tasks.json"
    $tasksContent = Get-Content $tasksPath -Raw
    $tasksContent = $tasksContent -replace "atmega328pb", $MCU
    Set-Content -Path $tasksPath -Value $tasksContent
    
    # В c_cpp_properties.json
    $cppPropsPath = Join-Path $TargetVSCodePath "c_cpp_properties.json"
    $cppPropsContent = Get-Content $cppPropsPath -Raw
    
    # Определить define для нового MCU (упрощенно)
    $mcuUpper = $MCU.ToUpper() -replace "ATMEGA", "ATmega"
    $cppPropsContent = $cppPropsContent -replace "__AVR_ATmega328PB__", "__AVR_${mcuUpper}__"
    Set-Content -Path $cppPropsPath -Value $cppPropsContent
    
    Write-Host "✅ Микроконтроллер обновлен: $MCU" -ForegroundColor Green
}

Write-Host ""
Write-Host "🎉 Конфигурация успешно установлена!" -ForegroundColor Green
Write-Host "Откройте проект в VS Code: code `"$TargetProjectPath`"" -ForegroundColor Cyan
Write-Host ""
Write-Host "Доступные задачи:" -ForegroundColor Yellow
Write-Host "  - Ctrl+Shift+B : Компиляция" -ForegroundColor White
Write-Host "  - Upload to Device : Компиляция + прошивка" -ForegroundColor White
