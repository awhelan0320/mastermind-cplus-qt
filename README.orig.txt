python3 -m venv venv

>source ./venv/bin/activate

Install Conan
https://docs.conan.io/2/installation.html

Pip install conan

pip install conan --upgrade 

From <https://docs.conan.io/2/installation.html> 

You need to create a conan profile before you can use it.
>conan profile detect



conan install . -c tools.build:jobs=4 --output-folder=build --build=missing 

cd build
cmake .. -DCMAKE_TOOLCHAIN_FILE=conan_toolchain.cmake -DCMAKE_BUILD_TYPE=Release
make -j

