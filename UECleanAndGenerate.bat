@echo off
echo - The Unreal Engine cleanup process has been started.

:: Ana Proje Klasörleri
if exist Binaries (
    rmdir /s /q Binaries
    echo - "Binaries" folder deleted.
)

if exist Intermediate (
    rmdir /s /q Intermediate
    echo - "Intermediate" folder deleted.
)

if exist Saved (
    rmdir /s /q Saved
    echo - "Saved" folder deleted.
)

if exist DerivedDataCache (
    rmdir /s /q DerivedDataCache
    echo - "DerivedDataCache" folder deleted.
)

:: Eklenti (Plugin) Klasörleri
set PLUGIN_NAME=CrowLib

if exist "Plugins\%PLUGIN_NAME%" (
    echo - Checking plugin: "%PLUGIN_NAME%"
    
    if exist "Plugins\%PLUGIN_NAME%\Binaries" (
        rmdir /s /q "Plugins\%PLUGIN_NAME%\Binaries"
        echo - "%PLUGIN_NAME%\Binaries" folder deleted.
    )
    
    if exist "Plugins\%PLUGIN_NAME%\Intermediate" (
        rmdir /s /q "Plugins\%PLUGIN_NAME%\Intermediate"
        echo - "%PLUGIN_NAME%\Intermediate" folder deleted.
    )
) else (
    echo - Plugin "%PLUGIN_NAME%" not found, skipping plugin cleanup.
)

:: Dosyaları Yeniden Oluşturma
echo - Regenerating Unreal Engine files...

for %%f in (*.uproject) do (
    "C:\Program Files\Epic Games\Launcher\Engine\Binaries\Win64\UnrealVersionSelector.exe" /projectfiles "%%~DPFf"
)

echo - Completed