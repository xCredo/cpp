#!/bin/bash

# Создаем директорию сборки
mkdir -p build
cd build || exit

# Генерируем файлы сборки
cmake ..

# Собираем проект
cmake --build . -- -j$(nproc)

# Копируем клиентское приложение
mkdir -p ../client
cp libinstructions_c.so ../client/

echo "Build completed. Run client with:"
echo "cd client && LD_LIBRARY_PATH=. python3 client.py"