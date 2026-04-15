
cmake_minimum_required (VERSION 3.8)



set(CMAKE_CXX_STANDARD 17)


find_package(nlohmann_json CONFIG REQUIRED)

add_executable (lxfy "lxfy.cpp" "lxfy.h")


target_include_directories(lxfy PRIVATE 
    ${CMAKE_SOURCE_DIR}/lxfy/lib/sentencepiece/include
    ${CMAKE_SOURCE_DIR}/lxfy/lib/CTranslate2/include
)
target_link_libraries(lxfy PRIVATE
    ${CMAKE_SOURCE_DIR}/lxfy/lib/sentencepiece/lib/sentencepiece.lib
    ${CMAKE_SOURCE_DIR}/lxfy/lib/sentencepiece/lib/sentencepiece_train.lib
    ${CMAKE_SOURCE_DIR}/lxfy/lib/CTranslate2/lib/ctranslate2.lib

)
target_link_libraries(lxfy PRIVATE nlohmann_json::nlohmann_json)

add_custom_command(TARGET lxfy POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
        "${CMAKE_SOURCE_DIR}/lxfy/lib/CTranslate2/bin/ctranslate2.dll"
        $<TARGET_FILE_DIR:lxfy>
)
add_custom_command(TARGET lxfy POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
        "${CMAKE_SOURCE_DIR}/lxfy/lib/CTranslate2/bin/libiomp5md.dll"
        $<TARGET_FILE_DIR:lxfy>
)
if(MSVC)
  set(SPM_ENABLE_MSVC_MT_BUILD_DEFAULT ON)  # 默认开启 /MT
endif()