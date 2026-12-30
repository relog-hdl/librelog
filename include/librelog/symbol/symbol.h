#pragma once

// clang-format off
#define USING_LIBRELOG_SYMBOL_SYMBOLS \
using librelog::symbol::IRelogSymbol; \
using librelog::symbol::RelogModule; \
using librelog::symbol::RelogParameter; \
using librelog::symbol::RelogGenvar; \
using librelog::symbol::RelogEntity; \
using librelog::symbol::RelogSymbolType;

#define USING_LIBRELOG_SYMBOL_SYMBOL_TABLE \
using librelog::symbol::RelogSymbolTable;
// clang-format on

namespace librelog::symbol
{

struct IRelogSymbol;

struct RelogModule;

struct RelogParameter;

struct RelogGenvar;

struct RelogEntity;

class RelogSymbolTable;

enum RelogSymbolType
{
	Type_IRelogSymbol,
	Type_RelogModule,
	Type_RelogParameter,
	Type_RelogGenvar,
	Type_RelogEntity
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
struct CompileTypeToRelogSymbolType_<RelogGenvar>
{
		static constexpr RelogSymbolType value = RelogSymbolType::Type_RelogGenvar;
};

template<>
struct CompileTypeToRelogSymbolType_<RelogEntity>
{
		static constexpr RelogSymbolType value = RelogSymbolType::Type_RelogEntity;
};

template<typename T>
inline constexpr RelogSymbolType CompileTypeToRelogSymbolType = CompileTypeToRelogSymbolType_<T>::value;

} // namespace librelog::symbol
