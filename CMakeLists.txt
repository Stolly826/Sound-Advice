cmake_minimum_required(VERSION 3.22)

# ---------------------------------------------------------------------------
# Portable release settings (must come before project() / any targets)
# ---------------------------------------------------------------------------
# macOS: one universal .app that runs on Apple Silicon and Intel Macs.
# (Guarded: ggml reads CMAKE_OSX_ARCHITECTURES to pick its CPU code even on Windows.
#  On macOS, a universal build makes ggml use its generic CPU code; Metal still
#  accelerates transcription.)
if(CMAKE_HOST_APPLE)
    set(CMAKE_OSX_ARCHITECTURES "arm64;x86_64" CACHE STRING "macOS architectures to build")
    set(CMAKE_OSX_DEPLOYMENT_TARGET "11.0" CACHE STRING "Minimum macOS version")
endif()

# Windows: link the MSVC runtime statically so users don't need the VC++ redistributable.
# The policy default makes fetched dependencies that ask for an older CMake honour it too.
set(CMAKE_POLICY_DEFAULT_CMP0091 NEW)
set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")

project(SoundAdvice VERSION 1.0.0 LANGUAGES C CXX)

# ---------------------------------------------------------------------------
# JUCE
# ---------------------------------------------------------------------------
# Change the tag here if the team moves versions (PR #3 uses 9.0.4).
# Or override without editing:  cmake -B build -DSOUNDADVICE_JUCE_TAG=9.0.4
set(SOUNDADVICE_JUCE_TAG "9.0.3" CACHE STRING "JUCE git tag to download")

# Already have JUCE cloned somewhere? Skip the download with:
#   cmake -B build -DFETCHCONTENT_SOURCE_DIR_JUCE=C:/path/to/JUCE
include(FetchContent)
FetchContent_Declare(
    JUCE
    GIT_REPOSITORY https://github.com/juce-framework/JUCE.git
    GIT_TAG        ${SOUNDADVICE_JUCE_TAG}
    GIT_SHALLOW    TRUE
)
FetchContent_MakeAvailable(JUCE)

set(WHISPER_BUILD_TESTS OFF CACHE BOOL "" FORCE)
set(WHISPER_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(WHISPER_BUILD_SERVER OFF CACHE BOOL "" FORCE)
set(WHISPER_BUILD_BENCHMARKS OFF CACHE BOOL "" FORCE)
set(BUILD_SHARED_LIBS OFF CACHE BOOL "Build Whisper dependencies as static libraries" FORCE)
# Portable ggml build for installers:
#  - GGML_NATIVE OFF: don't tune for the build machine's CPU (a CI runner with AVX-512
#    would otherwise produce an exe that crashes on many users' PCs).
#  - GGML_OPENMP OFF: MSVC's OpenMP needs vcomp140.dll from the VC++ redistributable;
#    ggml's own thread pool is used instead.
#  - GGML_METAL_EMBED_LIBRARY ON: compile the Metal shaders into the binary instead of
#    loading ggml-metal.metal from disk at runtime (macOS).
#  - x86 baseline SSE4.2 (every x64 CPU from roughly 2011 on, including low-end
#    Celeron/Pentium Silver chips without AVX). Only transcription speed is affected.
set(GGML_NATIVE OFF CACHE BOOL "" FORCE)
set(GGML_OPENMP OFF CACHE BOOL "" FORCE)
set(GGML_SSE42  ON  CACHE BOOL "" FORCE)
foreach(_ggml_isa AVX AVX2 FMA F16C BMI2 AVX_VNNI AVX512)
    set(GGML_${_ggml_isa} OFF CACHE BOOL "" FORCE)
endforeach()
set(GGML_METAL_EMBED_LIBRARY ON CACHE BOOL "" FORCE)
FetchContent_Declare(
    whisper_cpp
    GIT_REPOSITORY https://github.com/ggerganov/whisper.cpp.git
    GIT_TAG        v1.7.6
    GIT_SHALLOW    TRUE
)
FetchContent_MakeAvailable(whisper_cpp)

# ---------------------------------------------------------------------------
# TagLib
# ---------------------------------------------------------------------------
# Reads the song title, artist, album etc. from the file tags (see Source/SongData.h).
set(BUILD_SHARED_LIBS OFF CACHE BOOL "" FORCE)
set(BUILD_TESTING     OFF CACHE BOOL "" FORCE)
set(BUILD_EXAMPLES    OFF CACHE BOOL "" FORCE)
set(BUILD_BINDINGS    OFF CACHE BOOL "" FORCE)
set(WITH_ZLIB         OFF CACHE BOOL "" FORCE)
FetchContent_Declare(
    taglib
    GIT_REPOSITORY https://github.com/taglib/taglib.git
    GIT_TAG        v2.0.2
    GIT_SHALLOW    TRUE
)
FetchContent_MakeAvailable(taglib)

# ---------------------------------------------------------------------------
# The app
# ---------------------------------------------------------------------------
# juce_add_gui_app (not plain add_executable) gives us a real Windows GUI exe
# and a proper .app bundle on macOS.
#
# PRODUCT_NAME sets the exe / .app name (MixForge.exe, MixForge.app) and window title.
# User data stays in the existing per-user folders (see MusicLibrary.cpp), so renaming
# the product doesn't orphan anyone's library.
juce_add_gui_app(SoundAdvice
    PRODUCT_NAME  "MixForge"
    COMPANY_NAME  "Sound Advice Team"
    BUNDLE_ID     "com.soundadvice.app"
    VERSION       ${PROJECT_VERSION}
    # No audio input is opened (AudioEngine uses 0 input channels), so no
    # MICROPHONE_PERMISSION_ENABLED is needed.
    # App icon (exe, taskbar, shortcuts, .app). Drawn by Resources/make_icon.py.
    ICON_BIG      "${CMAKE_CURRENT_SOURCE_DIR}/Resources/Icon.png"
)

# Add new .cpp files here as the frontend grows.
target_sources(SoundAdvice PRIVATE
    Source/Main.cpp
    Source/MainComponent.cpp
    Source/MainComponent.h
    Source/AudioEngine.cpp
    Source/AudioEngine.h
    Source/FadeCurve.h
    Source/LocalTranscriber.cpp
    Source/LocalTranscriber.h
    Source/Sidebar.cpp
    Source/Sidebar.h
    Source/SoundAdviceLookAndFeel.cpp
    Source/SoundAdviceLookAndFeel.h
    Source/Theme.h
    Source/Pages/AddSongDialog.cpp
    Source/Pages/AddSongDialog.h
    Source/Pages/PickSongDialog.cpp
    Source/Pages/PickSongDialog.h
    Source/Pages/SaveTransitionDialog.cpp
    Source/Pages/SaveTransitionDialog.h
    Source/Pages/Transition.h
    Source/Pages/MainMenuPage.cpp
    Source/Pages/MainMenuPage.h
    Source/Pages/NewPlaylistDialog.cpp
    Source/Pages/NewPlaylistDialog.h
    Source/Pages/NewPlaylistRow.cpp
    Source/Pages/NewPlaylistRow.h
    Source/Pages/Playlist.h
    Source/Pages/PlaylistDetailPage.cpp
    Source/Pages/PlaylistDetailPage.h
    Source/Pages/PlaylistRow.cpp
    Source/Pages/PlaylistRow.h
    Source/Pages/PlaylistsPage.cpp
    Source/Pages/PlaylistsPage.h
    Source/Pages/PlaylistsSidebarContent.cpp
    Source/Pages/PlaylistsSidebarContent.h
    Source/Pages/MixingPage.cpp
    Source/Pages/MixingPage.h
    Source/Pages/SongChartComponent.cpp
    Source/Pages/SongChartComponent.h
    Source/Pages/Song.h
    Source/Pages/SongDetailDialog.cpp
    Source/Pages/SongDetailDialog.h
    Source/Pages/SongRow.cpp
    Source/Pages/SongRow.h
    Source/Pages/SongSort.h
    Source/Pages/SongsSidebarContent.cpp
    Source/Pages/SongsSidebarContent.h
    Source/Pages/SongsPage.cpp
    Source/Pages/SongsPage.h
    Source/Pages/TransitionsPage.cpp
    Source/Pages/TransitionsPage.h
    Source/MusicLibrary.cpp
    Source/MusicLibrary.h
    Source/SongData.h
    Source/SongSettings.h
)

# Custom fonts: every .ttf/.otf in Resources/Fonts gets embedded into the exe.
# Re-run CMake after adding or removing a font file.
file(GLOB SOUNDADVICE_FONT_FILES CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/Resources/Fonts/*.ttf"
    "${CMAKE_CURRENT_SOURCE_DIR}/Resources/Fonts/*.otf"
)

if(SOUNDADVICE_FONT_FILES)
    juce_add_binary_data(SoundAdviceFonts
        HEADER_NAME FontData.h
        NAMESPACE   FontData
        SOURCES     ${SOUNDADVICE_FONT_FILES}
    )
    target_link_libraries(SoundAdvice PRIVATE SoundAdviceFonts)
    target_compile_definitions(SoundAdvice PRIVATE SOUNDADVICE_HAS_FONTS=1)
endif()

target_compile_features(SoundAdvice PRIVATE cxx_std_17)

# TagLib only exports its include folders when installed, so point at them directly.
target_include_directories(SoundAdvice SYSTEM PRIVATE
    ${taglib_SOURCE_DIR}/taglib
    ${taglib_SOURCE_DIR}/taglib/toolkit
)

target_compile_definitions(SoundAdvice PRIVATE
    JUCE_APPLICATION_NAME_STRING="$<TARGET_PROPERTY:SoundAdvice,JUCE_PRODUCT_NAME>"
    JUCE_APPLICATION_VERSION_STRING="$<TARGET_PROPERTY:SoundAdvice,JUCE_VERSION>"
    JUCE_USE_MP3AUDIOFORMAT=1     # play MP3s, not just WAV
    JUCE_USE_CURL=0               # we don't need networking
    JUCE_WEB_BROWSER=0            # no embedded browser
    JUCE_DISPLAY_SPLASH_SCREEN=0
    TAGLIB_STATIC
)

target_link_libraries(SoundAdvice
    PRIVATE
        juce::juce_gui_basics      # windows, buttons, sliders, layout
        juce::juce_gui_extra
        juce::juce_audio_basics
        juce::juce_audio_formats   # reading WAV / MP3
        juce::juce_audio_devices   # speakers / Core Audio / WASAPI
        juce::juce_dsp #audio processing for bass and stuff
        juce::juce_audio_utils     # waveform thumbnails, device selector UI
        tag                        # TagLib, reading song details from file tags
        whisper                    # whisper.cpp, local song transcription
    PUBLIC
        juce::juce_recommended_config_flags
        juce::juce_recommended_lto_flags
        juce::juce_recommended_warning_flags
)

# ---------------------------------------------------------------------------
# Installers (CPack)
# ---------------------------------------------------------------------------
#   cmake --build build --config Release
#   cd build && cpack -C Release
# Windows -> NSIS setup .exe    macOS -> drag-and-drop .dmg
#
# Only the "Application" component is packaged. TagLib/whisper.cpp have their own
# install() rules (headers, static libs) that must not end up in the installer.
install(TARGETS SoundAdvice
    BUNDLE  DESTINATION .   COMPONENT Application
    RUNTIME DESTINATION bin COMPONENT Application
)

if(APPLE)
    # Ad-hoc sign the staged bundle so the universal binary has one consistent
    # signature (required to launch on Apple Silicon). This is not Developer ID
    # signing: users still need right-click > Open the first time.
    install(CODE [[
        execute_process(COMMAND codesign --force --deep --sign -
                        "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/MixForge.app"
                        RESULT_VARIABLE _sign_result)
        if(NOT _sign_result EQUAL 0)
            message(WARNING "Ad-hoc codesign of MixForge.app failed (${_sign_result})")
        endif()
    ]] COMPONENT Application)
endif()

# Write values to CPackConfig.cmake exactly as given (keeps the NSIS backslash paths intact).
set(CPACK_VERBATIM_VARIABLES YES)
set(CPACK_PACKAGE_NAME                "MixForge")
set(CPACK_PACKAGE_VENDOR              "Sound Advice Team")
set(CPACK_PACKAGE_DESCRIPTION_SUMMARY "MixForge - personal DJ software for building playlists and mixing transitions")
set(CPACK_PACKAGE_VERSION             ${PROJECT_VERSION})
set(CPACK_PACKAGE_INSTALL_DIRECTORY   "MixForge")
set(CPACK_RESOURCE_FILE_LICENSE       "${CMAKE_CURRENT_SOURCE_DIR}/LICENSE")
set(CPACK_INSTALL_CMAKE_PROJECTS      "${CMAKE_BINARY_DIR};${PROJECT_NAME};Application;/")

if(WIN32)
    set(CPACK_GENERATOR         "NSIS")
    set(CPACK_PACKAGE_FILE_NAME "MixForge-${PROJECT_VERSION}-Windows-x64-Setup")
    # Start Menu shortcut: <exe name without .exe>;<shortcut label>
    set(CPACK_PACKAGE_EXECUTABLES "MixForge;MixForge")

    set(CPACK_NSIS_PACKAGE_NAME   "MixForge")
    set(CPACK_NSIS_DISPLAY_NAME   "MixForge")
    set(CPACK_NSIS_INSTALL_ROOT   "$PROGRAMFILES64")
    set(CPACK_NSIS_INSTALLED_ICON_NAME "bin\\MixForge.exe")
    # Setup/uninstall exe icons: the .ico JUCE generates from ICON_BIG at configure time.
    set(CPACK_NSIS_MUI_ICON   "${CMAKE_BINARY_DIR}/SoundAdvice_artefacts/JuceLibraryCode/icon.ico")
    set(CPACK_NSIS_MUI_UNIICON "${CMAKE_BINARY_DIR}/SoundAdvice_artefacts/JuceLibraryCode/icon.ico")
    set(CPACK_NSIS_ENABLE_UNINSTALL_BEFORE_INSTALL ON)
    set(CPACK_NSIS_MANIFEST_DPI_AWARE ON)
    set(CPACK_NSIS_MUI_FINISHPAGE_RUN "MixForge.exe")   # "Run MixForge" checkbox at the end

    # A running MixForge.exe is locked and can't be replaced, which would leave the old
    # version installed. Ask the user to close it first (silent installs just stop).
    set(CPACK_NSIS_EXTRA_PREINSTALL_COMMANDS [=[
  checkMixForgeRunning:
  nsExec::ExecToStack 'cmd /c tasklist /FI "IMAGENAME eq MixForge.exe" /NH | find /I "MixForge.exe"'
  Pop $0
  Pop $1
  StrCmp $0 "0" 0 mixForgeNotRunning
    MessageBox MB_RETRYCANCEL|MB_ICONEXCLAMATION "MixForge is running. Please close it, then click Retry." /SD IDCANCEL IDRETRY checkMixForgeRunning
    Abort "Setup was cancelled because MixForge is still running."
  mixForgeNotRunning:
]=])

    # Optional desktop shortcut. CPack's built-in checkbox only appears together with
    # "add to PATH" options, which make no sense for a GUI app, so ask with a Yes/No box
    # instead. Silent installs (/S) default to No.
    set(CPACK_NSIS_EXTRA_INSTALL_COMMANDS [=[
  MessageBox MB_YESNO|MB_ICONQUESTION "Create a MixForge shortcut on the desktop?" /SD IDNO IDNO skipDesktopShortcut
    CreateShortCut "$DESKTOP\MixForge.lnk" "$INSTDIR\bin\MixForge.exe"
  skipDesktopShortcut:
]=])
    set(CPACK_NSIS_EXTRA_UNINSTALL_COMMANDS [=[
  Delete "$DESKTOP\MixForge.lnk"
]=])
elseif(APPLE)
    set(CPACK_GENERATOR         "DragNDrop")
    set(CPACK_PACKAGE_FILE_NAME "MixForge-${PROJECT_VERSION}-macOS-universal")
    set(CPACK_DMG_VOLUME_NAME   "MixForge")
    set(CPACK_DMG_FORMAT        "UDZO")
    # Don't turn LICENSE into a click-through agreement: that needs `hdiutil udifrez`,
    # which current macOS versions no longer ship.
    set(CPACK_DMG_SLA_USE_RESOURCE_FILE_LICENSE OFF)
    # DragNDrop adds an /Applications shortcut inside the .dmg by default.
endif()

include(CPack)
