cmake_minimum_required(VERSION 3.10)
project(BioGlitch)

set(CMAKE_CXX_STANDARD 17)

# Căutăm Raylib (trebuie să fie instalat pe sistem)
find_package(raylib REQUIRED)

# Adăugăm executabilul
add_executable(BioGlitch main.cpp)

# Linkăm librăriile necesare
target_link_libraries(BioGlitch raylib)

# Copiem shader-ul și imaginile în folderul de build automat
add_custom_command(TARGET BioGlitch POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
    ${CMAKE_SOURCE_DIR}/background.fs
    $<TARGET_FILE_DIR:BioGlitch>)
# Definim unde se instalează executabilul (standard Linux)
install(TARGETS bioglitch DESTINATION bin)

# Instalăm iconița în folderul de iconițe al sistemului
install(FILES bioglitch.png DESTINATION share/icons/hicolor/256x256/apps)

# Instalăm fișierul .desktop în folderul de aplicații
install(FILES bioglitch.desktop DESTINATION share/applications)

# Copiem shader-ul lângă executabil
install(FILES background.fs DESTINATION bin)