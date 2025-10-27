#!/bin/bash

# Удаляем директорию сборки
rm -rf build

# Удаляем скомпилированные библиотеки из client
rm -f client/libinstructions_c.so

echo "Project cleaned successfully"
