#include <librelog/ast/visitor/scope_identification.hpp>

#include <cassert>

// clang-format off
#define LIBRELOG_AST_SCOPE_IDENTIFICATION_VISITOR_VISIT_FUNCTION_HEADER(TYPE) \
void \
RelogScopeIdentificationNodeVisitor::visit(TYPE& node)

#define LIBRELOG_AST_SCOPE_IDENTIFICATION_VISITOR_VISIT_FUNCTION_SCOPE_OPENING(TYPE) \
void \
RelogScopeIdentificationNodeVisitor::visit(TYPE& node) \
{ \
	enscope(node); \
	node.admitToChildren(*this); \
	descope(); \
}

#define LIBRELOG_AST_SCOPE_IDENTIFICATION_VISITOR_VISIT_FUNCTION_FORWARDING(TYPE) \
void \
RelogScopeIdentificationNodeVisitor::visit(TYPE& node) \
{ \
	node.admitToChildren(*this); \
}

#define LIBRELOG_AST_SCOPE_IDENTIFICATION_VISITOR_VISIT_FUNCTION_FORWARDING_CHILD_FREE(TYPE) \
void \
RelogScopeIdentificationNodeVisitor::visit(TYPE& node) \
{ \
}
// clang-format on

namespace librelog::ast::visitor
{

using librelog::scope::RelogScope;

using librelog::scope::make_scope;

void
RelogScopeIdentificationNodeVisitor::enscopeRoot(IRelogNode& inciting_node)
{
	assert(m_scope_stack.empty());

	librelogstd::synced_ptr<RelogScope> new_scope = make_scope<RelogScope>();

	new_scope->m_declaration = inciting_node.m_self_ptr;
	inciting_node.setScope(new_scope);

	m_scope_stack.push(std::move(new_scope));
}

void
RelogScopeIdentificationNodeVisitor::enscope(IRelogNode& inciting_node)
{
	enscopeNoSelf(inciting_node);
	inciting_node.setScope(m_scope_stack.top());
}

void
RelogScopeIdentificationNodeVisitor::enscopeNoSelf(IRelogNode& inciting_node)
{
	assert(m_scope_stack.size() >= 1);

	librelogstd::synced_ptr<RelogScope> new_scope = make_scope<RelogScope>();
	m_scope_stack.top()->m_children.push_back(new_scope);
	new_scope->m_parent_ptr = m_scope_stack.top();

	new_scope->m_declaration = inciting_node.m_self_ptr;

	m_scope_stack.push(std::move(new_scope));
}

LIBRELOG_AST_SCOPE_IDENTIFICATION_VISITOR_VISIT_FUNCTION_HEADER(RelogModuleDeclaration)
{
	enscopeNoSelf(node);
	node.m_argument_scope = m_scope_stack.top();

	node.admitToChildren(*this);

	descope();
}

LIBRELOG_AST_SCOPE_IDENTIFICATION_VISITOR_VISIT_FUNCTION_HEADER(RelogModuleDefinition)
{
	enscopeNoSelf(node);
	node.m_argument_scope = m_scope_stack.top();

	node.admitToChildren(*this);

	descope();
}

LIBRELOG_AST_SCOPE_IDENTIFICATION_VISITOR_VISIT_FUNCTION_FORWARDING(RelogModuleParameterDeclaration);

LIBRELOG_AST_SCOPE_IDENTIFICATION_VISITOR_VISIT_FUNCTION_FORWARDING(RelogModuleConnectionDeclaration);

LIBRELOG_AST_SCOPE_IDENTIFICATION_VISITOR_VISIT_FUNCTION_FORWARDING(RelogModuleConnectionDeclarationAssignment);

LIBRELOG_AST_SCOPE_IDENTIFICATION_VISITOR_VISIT_FUNCTION_SCOPE_OPENING(RelogStatementList);

LIBRELOG_AST_SCOPE_IDENTIFICATION_VISITOR_VISIT_FUNCTION_HEADER(RelogTopLevelStatementList)
{
	enscopeRoot(node);

	node.admitToChildren(*this);

	descope();
}

LIBRELOG_AST_SCOPE_IDENTIFICATION_VISITOR_VISIT_FUNCTION_FORWARDING(RelogIfConditional);

LIBRELOG_AST_SCOPE_IDENTIFICATION_VISITOR_VISIT_FUNCTION_FORWARDING(RelogSwitchConditional);

LIBRELOG_AST_SCOPE_IDENTIFICATION_VISITOR_VISIT_FUNCTION_FORWARDING(RelogSwitchCase);

LIBRELOG_AST_SCOPE_IDENTIFICATION_VISITOR_VISIT_FUNCTION_FORWARDING(RelogWhileLoop);

LIBRELOG_AST_SCOPE_IDENTIFICATION_VISITOR_VISIT_FUNCTION_FORWARDING(RelogForLoop);

LIBRELOG_AST_SCOPE_IDENTIFICATION_VISITOR_VISIT_FUNCTION_FORWARDING(RelogAtEvent);

LIBRELOG_AST_SCOPE_IDENTIFICATION_VISITOR_VISIT_FUNCTION_FORWARDING(RelogAtEvery);

LIBRELOG_AST_SCOPE_IDENTIFICATION_VISITOR_VISIT_FUNCTION_FORWARDING(RelogAtEventSpecifierSignal);

LIBRELOG_AST_SCOPE_IDENTIFICATION_VISITOR_VISIT_FUNCTION_FORWARDING(RelogAtEventSpecifierSignalEdge);

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wunused-parameter"
LIBRELOG_AST_SCOPE_IDENTIFICATION_VISITOR_VISIT_FUNCTION_FORWARDING_CHILD_FREE(RelogAtEventSpecifierInit);
#pragma GCC diagnostic pop

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wunused-parameter"
LIBRELOG_AST_SCOPE_IDENTIFICATION_VISITOR_VISIT_FUNCTION_FORWARDING_CHILD_FREE(RelogAtEventSpecifierAuto);
#pragma GCC diagnostic pop

LIBRELOG_AST_SCOPE_IDENTIFICATION_VISITOR_VISIT_FUNCTION_FORWARDING(RelogRepeat);

LIBRELOG_AST_SCOPE_IDENTIFICATION_VISITOR_VISIT_FUNCTION_SCOPE_OPENING(RelogGenerate);

LIBRELOG_AST_SCOPE_IDENTIFICATION_VISITOR_VISIT_FUNCTION_FORWARDING(RelogModuleInstantiation);

LIBRELOG_AST_SCOPE_IDENTIFICATION_VISITOR_VISIT_FUNCTION_FORWARDING(RelogModuleParameterNamed);

LIBRELOG_AST_SCOPE_IDENTIFICATION_VISITOR_VISIT_FUNCTION_FORWARDING(RelogModuleConnectionNamed);

LIBRELOG_AST_SCOPE_IDENTIFICATION_VISITOR_VISIT_FUNCTION_FORWARDING(RelogDelayStatement);

LIBRELOG_AST_SCOPE_IDENTIFICATION_VISITOR_VISIT_FUNCTION_FORWARDING(RelogDeclarationList);

LIBRELOG_AST_SCOPE_IDENTIFICATION_VISITOR_VISIT_FUNCTION_FORWARDING(RelogAssignment);

LIBRELOG_AST_SCOPE_IDENTIFICATION_VISITOR_VISIT_FUNCTION_FORWARDING(RelogLoopAssignment);

LIBRELOG_AST_SCOPE_IDENTIFICATION_VISITOR_VISIT_FUNCTION_FORWARDING(RelogDeclarationAssignment);

LIBRELOG_AST_SCOPE_IDENTIFICATION_VISITOR_VISIT_FUNCTION_FORWARDING(RelogBitSelect);

LIBRELOG_AST_SCOPE_IDENTIFICATION_VISITOR_VISIT_FUNCTION_FORWARDING(RelogPartSelect);

LIBRELOG_AST_SCOPE_IDENTIFICATION_VISITOR_VISIT_FUNCTION_FORWARDING(RelogConcatenation);

LIBRELOG_AST_SCOPE_IDENTIFICATION_VISITOR_VISIT_FUNCTION_FORWARDING(RelogReplication);

LIBRELOG_AST_SCOPE_IDENTIFICATION_VISITOR_VISIT_FUNCTION_FORWARDING(RelogModifiedValue);

LIBRELOG_AST_SCOPE_IDENTIFICATION_VISITOR_VISIT_FUNCTION_FORWARDING(RelogValueModifierDelay);

LIBRELOG_AST_SCOPE_IDENTIFICATION_VISITOR_VISIT_FUNCTION_FORWARDING(RelogValueModifierRepeated);

LIBRELOG_AST_SCOPE_IDENTIFICATION_VISITOR_VISIT_FUNCTION_FORWARDING(RelogValueModifierAtEventSpecifierList);

LIBRELOG_AST_SCOPE_IDENTIFICATION_VISITOR_VISIT_FUNCTION_FORWARDING(RelogUnaryOperator);

LIBRELOG_AST_SCOPE_IDENTIFICATION_VISITOR_VISIT_FUNCTION_FORWARDING(RelogBinaryOperator);

LIBRELOG_AST_SCOPE_IDENTIFICATION_VISITOR_VISIT_FUNCTION_FORWARDING(RelogTernaryConditional);

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wunused-parameter"
LIBRELOG_AST_SCOPE_IDENTIFICATION_VISITOR_VISIT_FUNCTION_FORWARDING_CHILD_FREE(RelogMagicType);
#pragma GCC diagnostic pop

LIBRELOG_AST_SCOPE_IDENTIFICATION_VISITOR_VISIT_FUNCTION_FORWARDING(RelogDirectionalType);

LIBRELOG_AST_SCOPE_IDENTIFICATION_VISITOR_VISIT_FUNCTION_FORWARDING(RelogRangedType);

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wunused-parameter"
LIBRELOG_AST_SCOPE_IDENTIFICATION_VISITOR_VISIT_FUNCTION_FORWARDING_CHILD_FREE(RelogNetType);
#pragma GCC diagnostic pop

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wunused-parameter"
LIBRELOG_AST_SCOPE_IDENTIFICATION_VISITOR_VISIT_FUNCTION_FORWARDING_CHILD_FREE(RelogVariableType);
#pragma GCC diagnostic pop

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wunused-parameter"
LIBRELOG_AST_SCOPE_IDENTIFICATION_VISITOR_VISIT_FUNCTION_FORWARDING_CHILD_FREE(RelogNamedType);
#pragma GCC diagnostic pop

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wunused-parameter"
LIBRELOG_AST_SCOPE_IDENTIFICATION_VISITOR_VISIT_FUNCTION_FORWARDING_CHILD_FREE(RelogAmbiguousIdentifier);
#pragma GCC diagnostic pop

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wunused-parameter"
LIBRELOG_AST_SCOPE_IDENTIFICATION_VISITOR_VISIT_FUNCTION_FORWARDING_CHILD_FREE(RelogParameterIdentifier);
#pragma GCC diagnostic pop

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wunused-parameter"
LIBRELOG_AST_SCOPE_IDENTIFICATION_VISITOR_VISIT_FUNCTION_FORWARDING_CHILD_FREE(RelogGenvarIdentifier);
#pragma GCC diagnostic pop

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wunused-parameter"
LIBRELOG_AST_SCOPE_IDENTIFICATION_VISITOR_VISIT_FUNCTION_FORWARDING_CHILD_FREE(RelogEntityIdentifier);
#pragma GCC diagnostic pop

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wunused-parameter"
LIBRELOG_AST_SCOPE_IDENTIFICATION_VISITOR_VISIT_FUNCTION_FORWARDING_CHILD_FREE(RelogNumberUnsigned);
#pragma GCC diagnostic pop

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wunused-parameter"
LIBRELOG_AST_SCOPE_IDENTIFICATION_VISITOR_VISIT_FUNCTION_FORWARDING_CHILD_FREE(RelogNumberBased);
#pragma GCC diagnostic pop

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wunused-parameter"
LIBRELOG_AST_SCOPE_IDENTIFICATION_VISITOR_VISIT_FUNCTION_FORWARDING_CHILD_FREE(RelogNumberReal);
#pragma GCC diagnostic pop

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wunused-parameter"
LIBRELOG_AST_SCOPE_IDENTIFICATION_VISITOR_VISIT_FUNCTION_FORWARDING_CHILD_FREE(RelogString);
#pragma GCC diagnostic pop

} // namespace librelog::ast::visitor
