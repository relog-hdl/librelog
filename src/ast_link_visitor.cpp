#include "librelog/ast_link_visitor.hpp"

// clang-format off
#define LIBRELOG_AST_LINK_VISITOR_VISIT_FUNCTION(TYPE) \
void \
RelogLinkNodeVisitor::visit(TYPE& node) \
{ \
	link(node); \
	node.admitToChildren(*this); \
	popStack(); \
}

#define LIBRELOG_AST_LINK_VISITOR_VISIT_FUNCTION_CHILD_FREE(TYPE) \
void \
RelogLinkNodeVisitor::visit(TYPE& node) \
{ \
	link(node); \
	popStack(); \
}
// clang-format on

namespace librelog::ast
{

void
RelogLinkNodeVisitor::linkRoot(IRelogNode& node)
{
	assert(m_link_stack.empty());

	node.m_parent_ptr = shared_nullptr;

	m_link_stack.push(std::shared_ptr{node.m_self_ptr});
}

void
RelogLinkNodeVisitor::link(IRelogNode& node)
{
	assert(m_link_stack.size() >= 1);

	node.m_parent_ptr = m_link_stack.top();

	m_link_stack.push(std::shared_ptr{node.m_self_ptr});
}

LIBRELOG_AST_LINK_VISITOR_VISIT_FUNCTION(RelogModuleDeclaration);

LIBRELOG_AST_LINK_VISITOR_VISIT_FUNCTION(RelogModuleDefinition);

LIBRELOG_AST_LINK_VISITOR_VISIT_FUNCTION(RelogModuleParameterDeclaration);

LIBRELOG_AST_LINK_VISITOR_VISIT_FUNCTION(RelogModuleConnectionDeclaration);

LIBRELOG_AST_LINK_VISITOR_VISIT_FUNCTION(RelogModuleConnectionDeclarationAssignment);

LIBRELOG_AST_LINK_VISITOR_VISIT_FUNCTION(RelogStatementList);

void
RelogLinkNodeVisitor::visit(RelogTopLevelStatementList& node)
{
	linkRoot(node);

	node.admitToChildren(*this);

	popStack();
}

LIBRELOG_AST_LINK_VISITOR_VISIT_FUNCTION(RelogIfConditional);

LIBRELOG_AST_LINK_VISITOR_VISIT_FUNCTION(RelogSwitchConditional);

LIBRELOG_AST_LINK_VISITOR_VISIT_FUNCTION(RelogSwitchCase);

LIBRELOG_AST_LINK_VISITOR_VISIT_FUNCTION(RelogWhileLoop);

LIBRELOG_AST_LINK_VISITOR_VISIT_FUNCTION(RelogForLoop);

LIBRELOG_AST_LINK_VISITOR_VISIT_FUNCTION(RelogAtEvent);

LIBRELOG_AST_LINK_VISITOR_VISIT_FUNCTION(RelogAtEvery);

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wsuggest-attribute=noreturn"
#pragma GCC diagnostic ignored "-Wunused-parameter"
void
RelogLinkNodeVisitor::visit(RelogAtEventSpecifier& node)
{
	std::abort(); // Nodes of this type will not be instanced
}
#pragma GCC diagnostic pop

LIBRELOG_AST_LINK_VISITOR_VISIT_FUNCTION(RelogAtEventSpecifierSignal);

LIBRELOG_AST_LINK_VISITOR_VISIT_FUNCTION(RelogAtEventSpecifierSignalEdge);

LIBRELOG_AST_LINK_VISITOR_VISIT_FUNCTION_CHILD_FREE(RelogAtEventSpecifierInit);

LIBRELOG_AST_LINK_VISITOR_VISIT_FUNCTION_CHILD_FREE(RelogAtEventSpecifierAuto);

LIBRELOG_AST_LINK_VISITOR_VISIT_FUNCTION(RelogRepeat);

LIBRELOG_AST_LINK_VISITOR_VISIT_FUNCTION(RelogGenerate);

LIBRELOG_AST_LINK_VISITOR_VISIT_FUNCTION(RelogModuleInstantiation);

LIBRELOG_AST_LINK_VISITOR_VISIT_FUNCTION(RelogModuleParameterNamed);

LIBRELOG_AST_LINK_VISITOR_VISIT_FUNCTION(RelogModuleConnectionNamed);

LIBRELOG_AST_LINK_VISITOR_VISIT_FUNCTION(RelogDelayStatement);

LIBRELOG_AST_LINK_VISITOR_VISIT_FUNCTION(RelogDeclarationList);

LIBRELOG_AST_LINK_VISITOR_VISIT_FUNCTION(RelogAssignment);

LIBRELOG_AST_LINK_VISITOR_VISIT_FUNCTION(RelogLoopAssignment);

LIBRELOG_AST_LINK_VISITOR_VISIT_FUNCTION(RelogDeclarationAssignment);

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wsuggest-attribute=noreturn"
#pragma GCC diagnostic ignored "-Wunused-parameter"
void
RelogLinkNodeVisitor::visit(RelogSelect& node)
{
	std::abort(); // Nodes of this type will not be instanced
}
#pragma GCC diagnostic pop

LIBRELOG_AST_LINK_VISITOR_VISIT_FUNCTION(RelogBitSelect);

LIBRELOG_AST_LINK_VISITOR_VISIT_FUNCTION(RelogPartSelect);

LIBRELOG_AST_LINK_VISITOR_VISIT_FUNCTION(RelogConcatenation);

LIBRELOG_AST_LINK_VISITOR_VISIT_FUNCTION(RelogReplication);

LIBRELOG_AST_LINK_VISITOR_VISIT_FUNCTION(RelogModifiedValue);

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wsuggest-attribute=noreturn"
#pragma GCC diagnostic ignored "-Wunused-parameter"
void
RelogLinkNodeVisitor::visit(RelogValueModifier& node)
{
	std::abort(); // Nodes of this type will not be instanced
}
#pragma GCC diagnostic pop

LIBRELOG_AST_LINK_VISITOR_VISIT_FUNCTION(RelogValueModifierDelay);

LIBRELOG_AST_LINK_VISITOR_VISIT_FUNCTION(RelogValueModifierRepeated);

LIBRELOG_AST_LINK_VISITOR_VISIT_FUNCTION(RelogValueModifierAtEventSpecifierList);

LIBRELOG_AST_LINK_VISITOR_VISIT_FUNCTION(RelogUnaryOperator);

LIBRELOG_AST_LINK_VISITOR_VISIT_FUNCTION(RelogBinaryOperator);

LIBRELOG_AST_LINK_VISITOR_VISIT_FUNCTION(RelogTernaryConditional);

LIBRELOG_AST_LINK_VISITOR_VISIT_FUNCTION_CHILD_FREE(RelogIdentifier);

LIBRELOG_AST_LINK_VISITOR_VISIT_FUNCTION_CHILD_FREE(RelogNumberUnsigned);

LIBRELOG_AST_LINK_VISITOR_VISIT_FUNCTION_CHILD_FREE(RelogNumberBased);

LIBRELOG_AST_LINK_VISITOR_VISIT_FUNCTION_CHILD_FREE(RelogNumberReal);

LIBRELOG_AST_LINK_VISITOR_VISIT_FUNCTION_CHILD_FREE(RelogString);

} // namespace librelog::ast
