#pragma once

// clang-format off
#define USING_LIBRELOG_SYMBOL_SYMBOLS \
using librelog::symbol::IRelogSymbol; \
using librelog::symbol::RelogModule; \
using librelog::symbol::RelogParameter; \
using librelog::symbol::IRelogEntity; \
using librelog::symbol::RelogLogic; \
using librelog::symbol::RelogReference; \
using librelog::symbol::RelogSymbolType;
// clang-format on

namespace librelog::symbol
{

struct IRelogSymbol;

struct RelogModule;

struct RelogParameter;

struct IRelogEntity;

struct RelogLogic;

struct RelogReference;

class RelogSymbolTable;

enum RelogSymbolType
{
	Type_IRelogSymbol,
	Type_RelogModule,
	Type_RelogParameter,
	Type_IRelogEntity,
	Type_RelogLogic,
	Type_RelogReference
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
struct CompileTypeToRelogSymbolType_<RelogParameter>
{
		static constexpr RelogSymbolType value = RelogSymbolType::Type_RelogParameter;
};

template<>
struct CompileTypeToRelogSymbolType_<IRelogEntity>
{
		static constexpr RelogSymbolType value = RelogSymbolType::Type_IRelogEntity;
};

template<>
struct CompileTypeToRelogSymbolType_<RelogLogic>
{
		static constexpr RelogSymbolType value = RelogSymbolType::Type_RelogLogic;
};

template<>
struct CompileTypeToRelogSymbolType_<RelogReference>
{
		static constexpr RelogSymbolType value = RelogSymbolType::Type_RelogReference;
};

template<typename T>
inline constexpr RelogSymbolType CompileTypeToRelogSymbolType = CompileTypeToRelogSymbolType_<T>::value;

} // namespace librelog::symbol
