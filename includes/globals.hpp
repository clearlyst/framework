#pragma once
#define NOMINMAX
#include <windows.h>
#include <any>
#include <array>
#include <cmath>
#include <deque>
#include <mutex>
#include <string>
#include <vector>
#include <sstream>
#include <utility>
#include <cstdint>
#include <variant>
#include <optional>
#include <algorithm>
#include <functional>
#include <shared_mutex>
#include <unordered_map>

#include <d3d11.h>

#pragma comment(lib, "d3d11.lib")
#pragma comment(lib, "dxgi.lib")
#pragma comment(lib, "d3dcompiler.lib")
#pragma comment(lib, "freetype.lib")

#include "imgui.h"
#include "imgui_impl_win32.h"
#include "imgui_impl_dx11.h"
#include "imgui_freetype.h"
#include "imgui_internal.h"
#include "stb_image.h"