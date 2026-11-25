@echo off

set "phps="php-8.4.13 vs17" "php-8.5.5 vs17" "php-8.6.0RC5 vs18""

setlocal enabledelayedexpansion
for %%p in (%phps%) do (
    for /f "tokens=1,2" %%a in (%%p) do (
        set php_vers=%%a
        set cpp_vers=%%b

        set cmd=%~dp0php-fb-build.bat !php_vers! !cpp_vers! 1 x64
        echo =====================================================================
        echo Calling !cmd!
        call !cmd! || exit /b !ERRORLEVEL!

        set cmd=%~dp0php-fb-build.bat !php_vers! !cpp_vers! 0 x64
        echo =====================================================================
        echo Calling !cmd!
        call !cmd! || exit /b !ERRORLEVEL!
    )
)
endlocal
