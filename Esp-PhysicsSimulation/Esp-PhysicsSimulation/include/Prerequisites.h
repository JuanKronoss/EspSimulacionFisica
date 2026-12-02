#pragma once

/**
 * Includes
 */

#include <memory>
#include <cstdint>
#include <cstddef>
#include <vector>
#include <unordered_map>
#include <set>
#include <utility> // pair
#include <optional>
#include <string>
#include <fstream>
#include <algorithm>
#include <functional>
#include <iostream>
#include <exception>
#include <filesystem>

 /**
  * Using declarations
  */

using uint8 = std::uint8_t;
using uint16 = std::uint16_t;
using uint32 = std::uint32_t;
using uint64 = std::uint64_t;
using int8 = std::int8_t;
using int16 = std::int16_t;
using int32 = std::int32_t;
using int64 = std::int64_t;

using std::cout;
using std::cerr;
using std::make_shared;
using std::dynamic_pointer_cast;
using std::remove_if;
using std::forward;
using std::find;
using std::tie;
using std::to_string;
using std::function;

using Exception = std::exception;

template <typename T>
using SPtr = std::shared_ptr<T>;

template <typename T>
using WPtr = std::weak_ptr<T>;

template<class T>
using Vector = std::vector<T>;

template<class Key, class Value>
using UMap = std::unordered_map<Key, Value>;

template<class T>
using Set = std::set<T>;

template<class Key, class Value>
using Pair = std::pair<Key, Value>;

template <typename T>
using Optional = std::optional<T>;

using String = std::string;

using IFStream = std::ifstream;
using OFStream = std::ofstream;
using IOFStream = std::fstream;

template <typename Base, typename Derived>
using IsBaseOf = std::is_base_of<Base, Derived>;

const String ASSETS_PATH = "Assets/";
const String TEXTURES_PATH = ASSETS_PATH + "Textures/";
const String FONTS_PATH = ASSETS_PATH + "Fonts/";

constexpr float FPS = 60.0f;
constexpr float FRAME_RATE = 1.0f / FPS;
constexpr float FIXED_TIME_STEP = FRAME_RATE;

/**
 * @brief enum that represents the possible movement integrations
 */
enum MOVEMENT_MODE
{
  kEULER = 0,
  kVERLET,

  kM_COUNT
};

/**
 * @brief enum that represents the possible movement integrations
 */
enum KINEMATICS
{
  kFORWARD = 0,
  kINVERSE,

  kK_COUNT
};

/**
 * @brief enum that represents the possible inverse kinematics
 */
enum IKs
{
  kFABRIK = 0,
  kCCD,

  kI_COUNT
};