#include "librelog/ast_name_resolution_visitor.hpp"

#include "librelog/symbol.hpp"

#include <cassert>

// clang-format off
#define LIBRELOG_AST_SYMBOL_DECLARATION_VISITOR_VISIT_FUNCTION_HEADER(TYPE) \
void \
RelogNameResolutionNodeVisitor::visit(TYPE& node)

#define LIBRELOG_AST_SYMBOL_DECLARATION_VISITOR_VISIT_FUNCTION_FORWARDING(TYPE) \
void \
RelogNameResolutionNodeVisitor::visit(TYPE& node) \
{ \
	node.admitToChildren(*this); \
}

#define LIBRELOG_AST_SYMBOL_DECLARATION_VISITOR_VISIT_FUNCTION_FORWARDING_CHILD_FREE(TYPE) \
void \
RelogNameResolutionNodeVisitor::visit(TYPE& node) \
{ \
}
// clang-format on

namespace librelog::ast
{

USING_LIBRELOG_SYMBOL_SYMBOLS;
USING_LIBRELOG_SYMBOL_SYMBOL_TABLE;
USING_LIBRELOG_SYMBOL_UTILS;

// clang-format off
RelogNameResolutionNodeVisitor::RelogNameResolutionNodeVisitor(
	ErrorHandler<DetailedError<NameResolutionNodeVisitorError>> err_handler
) :
	m_err_handler(std::move(err_handler))
// clang-format on
{
}

bool
RelogNameResolutionNodeVisitor::checkIdentifierAvailability(IRelogNode& node, std::string& identifier)
{
	librelogstd::synced_ptr<RelogSymbolTable> table = node.getSymbolTable();

	RelogSymbolTable::Iterator it = table->lookup(identifier, true);

	if(it == table->end())
		return true;

	librelogstd::synced_ptr<IRelogNode> prev_decl = (*it)->getDeclaration().lock();

	// a valid symbol always has a valid declaration
	assert(prev_decl);

	// clang-format off
	m_err_handler(
		node,
		DetailedError(
			RelogNameResolutionNodeVisitor::IDENTIFIER_REDECLARATION,
			"previously declared at: " + prev_decl->m_loc.string()
		)
	);
	// clang-format on

	return false;
}

LIBRELOG_AST_SYMBOL_DECLARATION_VISITOR_VISIT_FUNCTION_HEADER(RelogModuleDeclaration)
{
	librelogstd::synced_ptr<RelogNamedType> decl_type_node = node.m_decl_type;

	if(!checkIdentifierAvailability(node, decl_type_node->m_type_name))
		return;

	// clang-format off
	librelogstd::synced_ptr<RelogModule> symbol
		= symbol::make_symbol<RelogModule, RelogModule>(
			decl_type_node->m_type_name
		);
	// clang-format on

	librelogstd::synced_ptr<IRelogNode> node_ptr = node.m_self_ptr.lock();

	// a valid node will always have a valid self_ptr
	assert(node_ptr);

	symbol->setDeclaration(node_ptr);
	decl_type_node->m_symbol = symbol;

	node.getSymbolTable()->insert(symbol);

	node.admitToChildren(*this);
}

LIBRELOG_AST_SYMBOL_DECLARATION_VISITOR_VISIT_FUNCTION_HEADER(RelogModuleDefinition)
{
	librelogstd::synced_ptr<RelogNamedType> defn_type_node = node.m_defn_type;

	librelogstd::synced_ptr<RelogSymbolTable> table = node.getSymbolTable();

	RelogSymbolTable::Iterator it = table->lookup(defn_type_node->m_type_name, true);

	librelogstd::synced_ptr<RelogModule> decl_symbol;

	if(it != table->end())
	{
		if((*it)->getType() != RelogSymbolType::Type_RelogModule)
		{
			librelogstd::synced_ptr<IRelogNode> prev_decl = (*it)->getDeclaration().lock();

			// a valid symbol always has a valid declaration
			assert(prev_decl);

			// clang-format off
			m_err_handler(
				node,
				DetailedError(
					RelogNameResolutionNodeVisitor::IDENTIFIER_REDECLARATION,
					"previously declared at: " + prev_decl->m_loc.string()
				)
			);
			// clang-format on

			return;
		}

		decl_symbol = as_symbol<RelogModule>(*it);

		if(!decl_symbol->m_definition.expired())
		{
			librelogstd::synced_ptr<IRelogNode> prev_defn = decl_symbol->m_definition.lock();

			// clang-format off
			m_err_handler(
				node,
				DetailedError(
					RelogNameResolutionNodeVisitor::MODULE_REDEFINITION,
					"previously defined at: " + prev_defn->m_loc.string()
				)
			);
			// clang-format on

			return;
		}
	}

	librelogstd::synced_ptr<IRelogNode> node_ptr = node.m_self_ptr.lock();

	// a valid node will always have a valid self_ptr
	assert(node_ptr);

	if(decl_symbol)
	{
		// TODO(Gleb Salmanov): Check argument sets identical between declaration
		//                      and definition, including names and types

		decl_symbol->m_definition = node_ptr;
		defn_type_node->m_symbol = decl_symbol;
	}
	else
	{
		// clang-format off
		librelogstd::synced_ptr<RelogModule> symbol
			= symbol::make_symbol<RelogModule, RelogModule>(
				defn_type_node->m_type_name
			);
		// clang-format on

		symbol->setDeclaration(node_ptr);
		symbol->m_definition = node_ptr;
		defn_type_node->m_symbol = symbol;

		node.getSymbolTable()->insert(symbol);
	}

	node.admitToChildren(*this);
}

LIBRELOG_AST_SYMBOL_DECLARATION_VISITOR_VISIT_FUNCTION_HEADER(RelogModuleParameterDeclaration)
{
	librelogstd::synced_ptr<RelogParameterIdentifier> identifier_node = node.m_identifier;

	if(!checkIdentifierAvailability(node, identifier_node->m_identifier))
		return;

	// clang-format off
	librelogstd::synced_ptr<RelogParameter> symbol
		= symbol::make_symbol<RelogParameter, RelogParameter>(
			identifier_node->m_identifier
		);
	// clang-format on

	librelogstd::synced_ptr<IRelogNode> node_ptr = node.m_self_ptr.lock();

	// a valid node will always have a valid self_ptr
	assert(node_ptr);

	symbol->setDeclaration(node_ptr);
	identifier_node->m_symbol = symbol;

	librelogstd::synced_ptr<IRelogNode> module_node = node.m_parent_ptr.lock();

	// in a valid tree, RelogModuleParameterDeclaration always has a parent
	assert(module_node);

	if(module_node->getType() == RelogNodeType::Type_RelogModuleDeclaration)
	{
		auto&& module_decl = as_node<RelogModuleDeclaration>(module_node);

		librelogstd::synced_ptr<RelogModule> module_symbol
			= as_symbol<RelogModule>(module_decl->m_decl_type->m_symbol);
		module_symbol->m_parameters.push_back(symbol);
	}
	else if(module_node->getType() == RelogNodeType::Type_RelogModuleDefinition)
	{
		auto&& module_defn = as_node<RelogModuleDefinition>(module_node);

		librelogstd::synced_ptr<RelogModule> module_symbol
			= as_symbol<RelogModule>(module_defn->m_defn_type->m_symbol);

		if(module_symbol->m_definition.lock() == module_symbol->getDeclaration().lock())
			module_symbol->m_parameters.push_back(symbol);
		else
		{
			bool found = false;
			for(auto&& mod_par_symbol : module_symbol->m_parameters)
			{
				if(mod_par_symbol->m_name == node.m_identifier->m_identifier)
				{
					// replace declaration parameter symbols with definition symbols
					// if module had a forward-declaration before definition

					mod_par_symbol.swap(symbol);

					mod_par_symbol->m_self_ptr = mod_par_symbol;
					identifier_node->m_symbol = mod_par_symbol;

					symbol = mod_par_symbol;

					found = true;
					break;
				}
			}

			if(!found)
			{
				// clang-format off
				m_err_handler(
					node,
					DetailedError(
						NameResolutionNodeVisitorError::PARAMETER_MISMATCH,
						"parameter used in definition, but not found in declaration: " + node.m_identifier->m_identifier
					)
				);
				// clang-format on
				return;
			}
		}

		librelogstd::synced_ptr<RelogStatementList> module_body = module_defn->m_body;
		module_body->getSymbolTable()->insert(symbol);
	}

	node.admitToChildren(*this);
}

LIBRELOG_AST_SYMBOL_DECLARATION_VISITOR_VISIT_FUNCTION_HEADER(RelogModuleConnectionDeclaration)
{
	librelogstd::synced_ptr<RelogEntityIdentifier> identifier_node = node.m_identifier;
	std::string& identifier = identifier_node->m_identifier;

	if(!checkIdentifierAvailability(node, identifier))
		return;

	librelogstd::synced_ptr<IRelogType> type_node = node.m_type;

	// clang-format off
	librelogstd::synced_ptr<RelogEntity> symbol = make_symbol<RelogEntity, RelogEntity>(
		type_node,
		identifier
	);
	// clang-format on

	librelogstd::synced_ptr<IRelogNode> node_ptr = node.m_self_ptr.lock();

	// a valid node will always have a valid self_ptr
	assert(node_ptr);

	symbol->setDeclaration(node_ptr);
	identifier_node->m_symbol = symbol;

	librelogstd::synced_ptr<IRelogNode> module_node = node.m_parent_ptr.lock();

	// in a valid tree, RelogModuleParameterDeclaration always has a parent
	assert(module_node);

	if(module_node->getType() == RelogNodeType::Type_RelogModuleDeclaration)
	{
		auto&& module_decl = as_node<RelogModuleDeclaration>(module_node);

		librelogstd::synced_ptr<RelogModule> module_symbol
			= as_symbol<RelogModule>(module_decl->m_decl_type->m_symbol);
		module_symbol->m_connections.push_back(symbol);
	}
	else if(module_node->getType() == RelogNodeType::Type_RelogModuleDefinition)
	{
		auto&& module_defn = as_node<RelogModuleDefinition>(module_node);

		librelogstd::synced_ptr<RelogModule> module_symbol
			= as_symbol<RelogModule>(module_defn->m_defn_type->m_symbol);

		if(module_symbol->m_definition.lock() == module_symbol->getDeclaration().lock())
			module_symbol->m_connections.push_back(symbol);
		else
		{
			bool found = false;
			for(auto&& mod_con_symbol : module_symbol->m_connections)
			{
				if(mod_con_symbol->m_name == node.m_identifier->m_identifier)
				{
					// replace declaration connection symbols with definition symbols
					// if module had a forward-declaration before definition

					mod_con_symbol.swap(symbol);

					mod_con_symbol->m_self_ptr = mod_con_symbol;
					identifier_node->m_symbol = mod_con_symbol;

					symbol = mod_con_symbol;

					found = true;
					break;
				}
			}

			if(!found)
			{
				// clang-format off
				m_err_handler(
					node,
					DetailedError(
						NameResolutionNodeVisitorError::CONNECTION_MISMATCH,
						"connection used in definition, but not found in declaration: " + node.m_identifier->m_identifier
					)
				);
				// clang-format on
				return;
			}
		}

		librelogstd::synced_ptr<RelogStatementList> module_body = module_defn->m_body;
		module_body->getSymbolTable()->insert(symbol);
	}

	node.admitToChildren(*this);
}

LIBRELOG_AST_SYMBOL_DECLARATION_VISITOR_VISIT_FUNCTION_HEADER(RelogModuleConnectionDeclarationAssignment)
{
	this->visit(static_cast<RelogModuleConnectionDeclaration&>(node));
}

LIBRELOG_AST_SYMBOL_DECLARATION_VISITOR_VISIT_FUNCTION_FORWARDING(RelogStatementList);

LIBRELOG_AST_SYMBOL_DECLARATION_VISITOR_VISIT_FUNCTION_FORWARDING(RelogTopLevelStatementList);

LIBRELOG_AST_SYMBOL_DECLARATION_VISITOR_VISIT_FUNCTION_FORWARDING(RelogIfConditional);

LIBRELOG_AST_SYMBOL_DECLARATION_VISITOR_VISIT_FUNCTION_FORWARDING(RelogSwitchConditional);

LIBRELOG_AST_SYMBOL_DECLARATION_VISITOR_VISIT_FUNCTION_FORWARDING(RelogSwitchCase);

LIBRELOG_AST_SYMBOL_DECLARATION_VISITOR_VISIT_FUNCTION_FORWARDING(RelogWhileLoop);

LIBRELOG_AST_SYMBOL_DECLARATION_VISITOR_VISIT_FUNCTION_FORWARDING(RelogForLoop);

LIBRELOG_AST_SYMBOL_DECLARATION_VISITOR_VISIT_FUNCTION_FORWARDING(RelogAtEvent);

LIBRELOG_AST_SYMBOL_DECLARATION_VISITOR_VISIT_FUNCTION_FORWARDING(RelogAtEvery);

LIBRELOG_AST_SYMBOL_DECLARATION_VISITOR_VISIT_FUNCTION_FORWARDING(RelogAtEventSpecifierSignal);

LIBRELOG_AST_SYMBOL_DECLARATION_VISITOR_VISIT_FUNCTION_FORWARDING(RelogAtEventSpecifierSignalEdge);

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wunused-parameter"
LIBRELOG_AST_SYMBOL_DECLARATION_VISITOR_VISIT_FUNCTION_FORWARDING_CHILD_FREE(RelogAtEventSpecifierInit);
#pragma GCC diagnostic pop

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wunused-parameter"
LIBRELOG_AST_SYMBOL_DECLARATION_VISITOR_VISIT_FUNCTION_FORWARDING_CHILD_FREE(RelogAtEventSpecifierAuto);
#pragma GCC diagnostic pop

LIBRELOG_AST_SYMBOL_DECLARATION_VISITOR_VISIT_FUNCTION_FORWARDING(RelogRepeat);

LIBRELOG_AST_SYMBOL_DECLARATION_VISITOR_VISIT_FUNCTION_HEADER(RelogGenerate)
{
	librelogstd::synced_ptr<RelogGenvarIdentifier> identifier_node = node.m_genvar;

	if(!checkIdentifierAvailability(node, identifier_node->m_identifier))
		return;

	// clang-format off
	librelogstd::synced_ptr<RelogGenvar> symbol = make_symbol<RelogGenvar, RelogGenvar>(
		identifier_node->m_identifier
	);
	// clang-format on

	librelogstd::synced_ptr<IRelogNode> node_ptr = node.m_self_ptr.lock();

	// a valid node will always have a valid self_ptr
	assert(node_ptr);

	symbol->setDeclaration(node_ptr);
	identifier_node->m_symbol = symbol;

	node.m_body->getSymbolTable()->insert(symbol);

	node.admitToChildren(*this);
}

LIBRELOG_AST_SYMBOL_DECLARATION_VISITOR_VISIT_FUNCTION_HEADER(RelogModuleInstantiation)
{
	librelogstd::synced_ptr<RelogNamedType> type_node = as_node<RelogNamedType>(node.m_module_identifier);
	librelogstd::synced_ptr<RelogEntityIdentifier> identifier_node = node.m_instance_identifier;

	if(!checkIdentifierAvailability(node, identifier_node->m_identifier))
		return;

	librelogstd::synced_ptr<RelogSymbolTable> table = node.getSymbolTable();

	// clang-format off
	RelogSymbolTable::Iterator it = table->lookup(
		type_node->m_type_name,
		std::unordered_set<RelogSymbolType>{
			RelogSymbolType::Type_RelogModule
		}
	);
	// clang-format on

	if(it == table->end())
	{
		// clang-format off
		m_err_handler(
			node,
			DetailedError(
				NameResolutionNodeVisitorError::IDENTIFIER_NOT_FOUND,
				"instantiation of undeclared module: " + type_node->m_type_name
			)
		);
		// clang-format on
		return;
	}

	// TODO(Gleb Salmanov): Check argument types

	librelogstd::synced_ptr<RelogModule> module_symbol = as_symbol<RelogModule>(*it);

	type_node->m_symbol = module_symbol;

	// clang-format off
	librelogstd::synced_ptr<RelogEntity> symbol = make_symbol<RelogEntity, RelogEntity>(
		type_node,
		identifier_node->m_identifier
	);
	// clang-format on

	librelogstd::synced_ptr<IRelogNode> node_ptr = node.m_self_ptr.lock();

	// a valid node will always have a valid self_ptr
	assert(node_ptr);

	symbol->setDeclaration(node_ptr);
	identifier_node->m_symbol = symbol;

	node.getSymbolTable()->insert(symbol);

	bool found;

	for(auto&& parameter : node.m_parameters)
	{
		if(parameter->getType() == RelogNodeType::Type_RelogModuleParameterNamed)
		{
			librelogstd::synced_ptr<RelogParameterIdentifier> p_identifier_node
				= as_node<RelogModuleParameterNamed>(parameter)->m_identifier;

			found = false;
			for(auto&& mod_par_symbol : module_symbol->m_parameters)
			{
				if(mod_par_symbol->m_name == p_identifier_node->m_identifier)
				{
					p_identifier_node->m_symbol = mod_par_symbol;
					found = true;
					break;
				}
			}

			if(!found)
			{
				// clang-format off
				m_err_handler(
					node,
					DetailedError(
						NameResolutionNodeVisitorError::NAMED_PARAMETER_NOT_FOUND,
						"named parameter not found during instantiation: " + p_identifier_node->m_identifier
					)
				);

				// bodge a symbol so that symbol resolution is not reattempted
				// but instantiation can proceed
				p_identifier_node->m_symbol
					= make_symbol<RelogParameter, RelogParameter>(
						RELOG_INVALID_SYMBOL_NAME
					);
				// clang-format on
			}
		}
	}

	for(auto&& connection : node.m_connections)
	{
		if(connection->getType() == RelogNodeType::Type_RelogModuleConnectionNamed)
		{
			librelogstd::synced_ptr<RelogEntityIdentifier> c_identifier_node
				= as_node<RelogModuleConnectionNamed>(connection)->m_identifier;

			found = false;
			for(auto&& mod_con_symbol : module_symbol->m_connections)
			{
				if(mod_con_symbol->m_name == c_identifier_node->m_identifier)
				{
					c_identifier_node->m_symbol = mod_con_symbol;
					found = true;
					break;
				}
			}

			if(!found)
			{
				// clang-format off
				m_err_handler(
					node,
					DetailedError(
						NameResolutionNodeVisitorError::NAMED_CONNECTION_NOT_FOUND,
						"named connection not found during instantiation: " + c_identifier_node->m_identifier
					)
				);

				// bodge a symbol so that symbol resolution is not reattempted
				// but instantiation can proceed
				c_identifier_node->m_symbol
					= make_symbol<RelogEntity, RelogEntity>(
						make_node<RelogMagicType, IRelogType>(node.m_loc),
						RELOG_INVALID_SYMBOL_NAME
					);
				// clang-format on
			}
		}
	}

	node.admitToChildren(*this);
}

LIBRELOG_AST_SYMBOL_DECLARATION_VISITOR_VISIT_FUNCTION_FORWARDING(RelogModuleParameterNamed);

LIBRELOG_AST_SYMBOL_DECLARATION_VISITOR_VISIT_FUNCTION_FORWARDING(RelogModuleConnectionNamed);

LIBRELOG_AST_SYMBOL_DECLARATION_VISITOR_VISIT_FUNCTION_FORWARDING(RelogDelayStatement);

LIBRELOG_AST_SYMBOL_DECLARATION_VISITOR_VISIT_FUNCTION_HEADER(RelogDeclarationList)
{
	auto&& type_node = node.m_type;

	bool br;
	librelogstd::synced_ptr<IRelogNode> identifier_node;
	librelogstd::synced_ptr<RelogEntity> symbol;

	for(auto&& declaration : node.m_declarations)
	{
		identifier_node = declaration;

		br = false;
		while(true)
		{
			switch(identifier_node->getType())
			{
				case RelogNodeType::Type_RelogDeclarationAssignment:
					identifier_node = as_node<RelogDeclarationAssignment>(identifier_node)->m_lvalue;
					break;
				case RelogNodeType::Type_RelogModifiedValue:
					identifier_node = as_node<RelogModifiedValue>(identifier_node)->m_value;
					break;
				case RelogNodeType::Type_RelogEntityIdentifier:
				default:
					br = true;
					break;
			}

			if(br)
				break;
		}

		assert(identifier_node);
		assert(identifier_node->getType() == Type_RelogEntityIdentifier);

		auto&& identifier = as_node<RelogEntityIdentifier>(identifier_node)->m_identifier;

		if(!checkIdentifierAvailability(node, identifier))
			continue;

		// clang-format off
		symbol = make_symbol<RelogEntity, RelogEntity>(
			type_node,
			identifier
		);
		// clang-format on

		symbol->setDeclaration(declaration);
		as_node<RelogEntityIdentifier>(identifier_node)->m_symbol = symbol;

		node.getSymbolTable()->insert(symbol);
	}

	node.admitToChildren(*this);
}

LIBRELOG_AST_SYMBOL_DECLARATION_VISITOR_VISIT_FUNCTION_FORWARDING(RelogAssignment);

LIBRELOG_AST_SYMBOL_DECLARATION_VISITOR_VISIT_FUNCTION_FORWARDING(RelogLoopAssignment);

LIBRELOG_AST_SYMBOL_DECLARATION_VISITOR_VISIT_FUNCTION_FORWARDING(RelogDeclarationAssignment);

LIBRELOG_AST_SYMBOL_DECLARATION_VISITOR_VISIT_FUNCTION_FORWARDING(RelogBitSelect);

LIBRELOG_AST_SYMBOL_DECLARATION_VISITOR_VISIT_FUNCTION_FORWARDING(RelogPartSelect);

LIBRELOG_AST_SYMBOL_DECLARATION_VISITOR_VISIT_FUNCTION_FORWARDING(RelogConcatenation);

LIBRELOG_AST_SYMBOL_DECLARATION_VISITOR_VISIT_FUNCTION_FORWARDING(RelogReplication);

LIBRELOG_AST_SYMBOL_DECLARATION_VISITOR_VISIT_FUNCTION_FORWARDING(RelogModifiedValue);

LIBRELOG_AST_SYMBOL_DECLARATION_VISITOR_VISIT_FUNCTION_FORWARDING(RelogValueModifierDelay);

LIBRELOG_AST_SYMBOL_DECLARATION_VISITOR_VISIT_FUNCTION_FORWARDING(RelogValueModifierRepeated);

LIBRELOG_AST_SYMBOL_DECLARATION_VISITOR_VISIT_FUNCTION_FORWARDING(RelogValueModifierAtEventSpecifierList);

LIBRELOG_AST_SYMBOL_DECLARATION_VISITOR_VISIT_FUNCTION_FORWARDING(RelogUnaryOperator);

LIBRELOG_AST_SYMBOL_DECLARATION_VISITOR_VISIT_FUNCTION_FORWARDING(RelogBinaryOperator);

LIBRELOG_AST_SYMBOL_DECLARATION_VISITOR_VISIT_FUNCTION_FORWARDING(RelogTernaryConditional);

LIBRELOG_AST_SYMBOL_DECLARATION_VISITOR_VISIT_FUNCTION_FORWARDING(RelogMagicType);

LIBRELOG_AST_SYMBOL_DECLARATION_VISITOR_VISIT_FUNCTION_FORWARDING(RelogDirectionalType);

LIBRELOG_AST_SYMBOL_DECLARATION_VISITOR_VISIT_FUNCTION_FORWARDING(RelogRangedType);

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wunused-parameter"
LIBRELOG_AST_SYMBOL_DECLARATION_VISITOR_VISIT_FUNCTION_FORWARDING_CHILD_FREE(RelogNetType);
#pragma GCC diagnostic pop

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wunused-parameter"
LIBRELOG_AST_SYMBOL_DECLARATION_VISITOR_VISIT_FUNCTION_FORWARDING_CHILD_FREE(RelogVariableType);
#pragma GCC diagnostic pop

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wunused-parameter"
LIBRELOG_AST_SYMBOL_DECLARATION_VISITOR_VISIT_FUNCTION_FORWARDING_CHILD_FREE(RelogNamedType);
#pragma GCC diagnostic pop

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wunused-parameter"
LIBRELOG_AST_SYMBOL_DECLARATION_VISITOR_VISIT_FUNCTION_HEADER(RelogAmbiguousIdentifier)
{
	librelogstd::synced_ptr<RelogSymbolTable> table = node.getSymbolTable();

	// clang-format off
	RelogSymbolTable::Iterator it = table->lookup(
		node.m_identifier,
		std::unordered_set<RelogSymbolType>{
			RelogSymbolType::Type_RelogParameter,
			RelogSymbolType::Type_RelogGenvar,
			RelogSymbolType::Type_RelogEntity,
		}
	);
	// clang-format on

	if(it == table->end())
	{
		// clang-format off
		m_err_handler(
			node,
			DetailedError(
				NameResolutionNodeVisitorError::IDENTIFIER_NOT_FOUND,
				"usage of undeclared symbol: " + node.m_identifier
			)
		);
		// clang-format on
		return;
	}

	librelogstd::synced_ptr<IRelogNode> node_ptr = node.m_self_ptr.lock();

	if((*it)->getType() == RelogSymbolType::Type_RelogParameter)
	{
		librelogstd::synced_ptr<RelogParameter> s = as_symbol<RelogParameter>(*it);

		replace_node<RelogParameterIdentifier>(node_ptr, as_node<RelogAmbiguousIdentifier>(node_ptr)->m_identifier);

		as_node<RelogParameterIdentifier>(node_ptr)->m_symbol = s;
	}
	else if((*it)->getType() == RelogSymbolType::Type_RelogGenvar)
	{
		librelogstd::synced_ptr<RelogGenvar> s = as_symbol<RelogGenvar>(*it);

		replace_node<RelogGenvarIdentifier>(node_ptr, as_node<RelogAmbiguousIdentifier>(node_ptr)->m_identifier);

		as_node<RelogGenvarIdentifier>(node_ptr)->m_symbol = s;
	}
	else if((*it)->getType() == RelogSymbolType::Type_RelogEntity)
	{
		librelogstd::synced_ptr<RelogEntity> s = as_symbol<RelogEntity>(*it);

		replace_node<RelogEntityIdentifier>(node_ptr, as_node<RelogAmbiguousIdentifier>(node_ptr)->m_identifier);

		as_node<RelogEntityIdentifier>(node_ptr)->m_symbol = s;
	}
}
#pragma GCC diagnostic pop

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wunused-parameter"
LIBRELOG_AST_SYMBOL_DECLARATION_VISITOR_VISIT_FUNCTION_HEADER(RelogParameterIdentifier)
{
	if(!node.m_symbol)
	{
		librelogstd::synced_ptr<RelogSymbolTable> table = node.getSymbolTable();

		// clang-format off
		RelogSymbolTable::Iterator it = table->lookup(
			node.m_identifier,
			std::unordered_set<RelogSymbolType>{
				RelogSymbolType::Type_RelogParameter
			}
		);
		// clang-format on

		if(it == table->end())
		{
			// clang-format off
			m_err_handler(
				node,
				DetailedError(
					NameResolutionNodeVisitorError::IDENTIFIER_NOT_FOUND,
					"usage of undeclared symbol: " + node.m_identifier
				)
			);
			// clang-format on
			return;
		}

		node.m_symbol = as_symbol<RelogParameter>(*it);
	}
}
#pragma GCC diagnostic pop

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wunused-parameter"
LIBRELOG_AST_SYMBOL_DECLARATION_VISITOR_VISIT_FUNCTION_HEADER(RelogGenvarIdentifier)
{
	if(!node.m_symbol)
	{
		librelogstd::synced_ptr<RelogSymbolTable> table = node.getSymbolTable();

		// clang-format off
		RelogSymbolTable::Iterator it = table->lookup(
			node.m_identifier,
			std::unordered_set<RelogSymbolType>{
				RelogSymbolType::Type_RelogGenvar
			}
		);
		// clang-format on

		if(it == table->end())
		{
			// clang-format off
			m_err_handler(
				node,
				DetailedError(
					NameResolutionNodeVisitorError::IDENTIFIER_NOT_FOUND,
					"usage of undeclared symbol: " + node.m_identifier
				)
			);
			// clang-format on
			return;
		}

		node.m_symbol = as_symbol<RelogGenvar>(*it);
	}
}
#pragma GCC diagnostic pop

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wunused-parameter"
LIBRELOG_AST_SYMBOL_DECLARATION_VISITOR_VISIT_FUNCTION_HEADER(RelogEntityIdentifier)
{
	if(!node.m_symbol)
	{
		librelogstd::synced_ptr<RelogSymbolTable> table = node.getSymbolTable();

		// clang-format off
		RelogSymbolTable::Iterator it = table->lookup(
			node.m_identifier,
			std::unordered_set<RelogSymbolType>{
				RelogSymbolType::Type_RelogEntity
			}
		);
		// clang-format on

		if(it == table->end())
		{
			// clang-format off
			m_err_handler(
				node,
				DetailedError(
					NameResolutionNodeVisitorError::IDENTIFIER_NOT_FOUND,
					"usage of undeclared symbol: " + node.m_identifier
				)
			);
			// clang-format on
			return;
		}

		node.m_symbol = as_symbol<RelogEntity>(*it);
	}
}
#pragma GCC diagnostic pop

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wunused-parameter"
LIBRELOG_AST_SYMBOL_DECLARATION_VISITOR_VISIT_FUNCTION_FORWARDING_CHILD_FREE(RelogNumberUnsigned);
#pragma GCC diagnostic pop

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wunused-parameter"
LIBRELOG_AST_SYMBOL_DECLARATION_VISITOR_VISIT_FUNCTION_FORWARDING_CHILD_FREE(RelogNumberBased);
#pragma GCC diagnostic pop

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wunused-parameter"
LIBRELOG_AST_SYMBOL_DECLARATION_VISITOR_VISIT_FUNCTION_FORWARDING_CHILD_FREE(RelogNumberReal);
#pragma GCC diagnostic pop

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wunused-parameter"
LIBRELOG_AST_SYMBOL_DECLARATION_VISITOR_VISIT_FUNCTION_FORWARDING_CHILD_FREE(RelogString);
#pragma GCC diagnostic pop

} // namespace librelog::ast
