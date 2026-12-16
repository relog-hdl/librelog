#pragma once

// clang-format off
#define USING_LIBRELOG_SYMBOL_SYMBOLS \
using librelog::symbol::IRelogSymbol; \
using librelog::symbol::RelogModule; \
using librelog::symbol::RelogReference; \
using librelog::symbol::RelogParameter; \
using librelog::symbol::RelogLogic; \
using librelog::symbol::RelogSymbolType;
// clang-format on

namespace librelog::symbol
{

struct IRelogSymbol;

struct RelogModule;

struct RelogReference;

struct RelogParameter;

struct RelogLogic;

class RelogSymbolTable;

enum RelogSymbolType
{
	Type_IRelogSymbol,
	Type_RelogModule,
	Type_RelogReference,
	Type_RelogParameter,
	Type_RelogLogic
};

// Intentional catch-all for unknown symbol types
template<typename T>
struct CompileTypeToRelogSymbolType_;

template<>
struct CompileTypeToRelogSymbolType_<IRelogSymbol>
{
		static constexpr RelogSymbolType value = RelogSymbolType::Type_IRelogSymbol;
};

template<>
struct CompileTypeToRelogSymbolType_<RelogModule>
{
		static constexpr RelogSymbolType value = RelogSymbolType::Type_RelogModule;
};

template<>
struct CompileTypeToRelogSymbolType_<RelogReference>
{
		static constexpr RelogSymbolType value = RelogSymbolType::Type_RelogReference;
};

template<>
struct CompileTypeToRelogSymbolType_<RelogParameter>
{
		static constexpr RelogSymbolType value = RelogSymbolType::Type_RelogParameter;
};

template<>
struct CompileTypeToRelogSymbolType_<RelogLogic>
{
		static constexpr RelogSymbolType value = RelogSymbolType::Type_RelogLogic;
};

template<typename T>
inline constexpr RelogSymbolType CompileTypeToRelogSymbolType = CompileTypeToRelogSymbolType_<T>::value;

} // namespace librelog::symbol
