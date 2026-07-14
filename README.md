# sdl3-mario

	cmake -S . -B build
	cmake --build build

    emcmake cmake -S . -B build-web -DCMAKE_BUILD_TYPE=Release -DWEB=ON
    cmake --build build-web --target mario -j2