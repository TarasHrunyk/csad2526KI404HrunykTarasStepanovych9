@echo off
REM Локальний CI: конфігурація, збірка, запуск тестів

set "BUILD_DIR=build"

IF NOT EXIST "%BUILD_DIR%" (
  mkdir "%BUILD_DIR%"
)
pushd "%BUILD_DIR%" || (
  echo Cannot enter build directory
  exit /b 1
)

echo Configuring...
cmake .. || goto FAIL

echo Building...
cmake --build . || goto FAIL

echo Running tests...
ctest --output-on-failure || goto FAIL

echo SUCCESS
popd
exit /b 0

:FAIL
echo FAILED
popd
exit /b 1