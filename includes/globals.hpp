#pragma once
#include <windows.h>
#include <any>
#include <array>
#include <cmath>
#include <string>
#include <sstream>
#include <vector>
#include <utility>
#include <cstdint>
#include <optional>
#include <algorithm>
#include <functional>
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