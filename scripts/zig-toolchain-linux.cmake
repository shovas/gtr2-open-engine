# SPDX-License-Identifier: MPL-2.0

# Linux-hosted cross-build toolchain for Open-rFactor PC target (x86_64-windows-gnu) using zig.
# Adapted from platforms/pc/cmake/zig-toolchain.cmake for Linux (no .cmd wrappers).

set(CMAKE_SYSTEM_NAME Windows)
set(CMAKE_SYSTEM_PROCESSOR AMD64)

get_filename_component(_rfpc_root "${CMAKE_CURRENT_LIST_DIR}/.." ABSOLUTE)
set(_rfpc_wrap "${_rfpc_root}/build/pc/zig-linux")

if(NOT EXISTS "${_rfpc_wrap}/cc")
  if(NOT RFPC_ZIG)
    set(RFPC_ZIG "$ENV{RFPC_ZIG}")
  endif()
  if(NOT RFPC_ZIG)
    execute_process(
      COMMAND python3 -c "import ziglang, os; p=os.path.join(os.path.dirname(ziglang.__file__), 'zig'); print(p if os.path.exists(p) else os.path.join(os.path.dirname(ziglang.__file__), 'zig.exe'))"
      OUTPUT_VARIABLE RFPC_ZIG OUTPUT_STRIP_TRAILING_WHITESPACE RESULT_VARIABLE _rfpc_py)
  endif()
  if(NOT RFPC_ZIG OR NOT EXISTS "${RFPC_ZIG}")
    message(FATAL_ERROR "zig not found: pip install ziglang==0.16.0, or set RFPC_ZIG to zig")
  endif()
  file(MAKE_DIRECTORY "${_rfpc_wrap}")
  file(WRITE "${_rfpc_wrap}/cc" "#!/usr/bin/env sh\nexec \"${RFPC_ZIG}\" cc -target x86_64-windows-gnu \"$@\"\n")
  file(WRITE "${_rfpc_wrap}/c++" "#!/usr/bin/env sh\nexec \"${RFPC_ZIG}\" c++ -target x86_64-windows-gnu \"$@\"\n")
  file(WRITE "${_rfpc_wrap}/ar" "#!/usr/bin/env sh\nexec \"${RFPC_ZIG}\" ar \"$@\"\n")
  file(WRITE "${_rfpc_wrap}/ranlib" "#!/usr/bin/env sh\nexec \"${RFPC_ZIG}\" ranlib \"$@\"\n")
  file(WRITE "${_rfpc_wrap}/rc" "#!/usr/bin/env sh\nexec \"${RFPC_ZIG}\" rc \"$@\"\n")
  execute_process(COMMAND chmod +x "${_rfpc_wrap}/cc" "${_rfpc_wrap}/c++" "${_rfpc_wrap}/ar" "${_rfpc_wrap}/ranlib" "${_rfpc_wrap}/rc")
endif()

set(CMAKE_C_COMPILER "${_rfpc_wrap}/cc")
set(CMAKE_CXX_COMPILER "${_rfpc_wrap}/c++")
set(CMAKE_AR "${_rfpc_wrap}/ar" CACHE FILEPATH "zig ar")
set(CMAKE_RANLIB "${_rfpc_wrap}/ranlib" CACHE FILEPATH "zig ranlib")
set(CMAKE_RC_COMPILER "${_rfpc_wrap}/rc")
