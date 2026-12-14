#include "librelog/ast_link_visitor.hpp"

namespace librelog::ast
{

// clang-format off
RelogLinkNodeVisitor::RelogLinkNodeVisitor(
	std::shared_ptr<IRelogNode> root
) :
	m_root(root)
// clang-format on
{
	m_link_stack.push_front(m_root);
}

void
RelogLinkNodeVisitor::linkRoot(IRelogNode& node)
{
	assert(m_link_stack.size() == 1);

	node.m_parent_ptr = shared_nullptr;
	node.m_self_ptr = m_root;
}

void
RelogLinkNodeVisitor::link(IRelogNode& node)
{
	assert(m_link_stack.size() >= 2);

	node.m_parent_ptr = m_link_stack.at(1);
	node.m_self_ptr = m_link_stack.at(0);
}

void
RelogLinkNodeVisitor::pushStackAndVisit(std::shared_ptr<IRelogNode>& node)
{
	m_link_stack.push_front(std::shared_ptr{node});
	node->admit(*this);
}

void
RelogLinkNodeVisitor::visit(RelogModuleDeclaration& node)
{
	link(node);

	pushStackAndVisit(node.m_identifier);
	for(auto&& parameter : node.m_parameters)
		pushStackAndVisit(parameter);
	for(auto&& connection : node.m_connections)
		pushStackAndVisit(connection);

	popStack();
}

void
RelogLinkNodeVisitor::visit(RelogModuleDefinition& node)
{
	link(node);

	pushStackAndVisit(node.m_identifier);
	for(auto&& parameter : node.m_parameters)
		pushStackAndVisit(parameter);
	for(auto&& connection : node.m_connections)
		pushStackAndVisit(connection);
	pushStackAndVisit(node.m_body);

	popStack();
}

void
RelogLinkNodeVisitor::visit(RelogModuleParameterDeclaration& node)
{
	link(node);

	pushStackAndVisit(node.m_identifier);
	pushStackAndVisit(node.m_default_expr);

	popStack();
}

void
RelogLinkNodeVisitor::visit(RelogModuleConnectionDeclaration& node)
{
	link(node);

	pushStackAndVisit(node.m_type);
	if(node.m_range.has_value())
	{
		pushStackAndVisit(node.m_range.value().first);
		pushStackAndVisit(node.m_range.value().second);
	}
	pushStackAndVisit(node.m_identifier);

	popStack();
}

void
RelogLinkNodeVisitor::visit(RelogModuleConnectionDeclarationAssignment& node)
{
	link(node);

	pushStackAndVisit(node.m_type);
	if(node.m_range.has_value())
	{
		pushStackAndVisit(node.m_range.value().first);
		pushStackAndVisit(node.m_range.value().second);
	}
	pushStackAndVisit(node.m_identifier);
	pushStackAndVisit(node.m_expr);

	popStack();
}

void
RelogLinkNodeVisitor::visit(RelogStatementList& node)
{
	link(node);

	for(auto&& statement : node.m_statements)
		pushStackAndVisit(statement);

	popStack();
}

void
RelogLinkNodeVisitor::visit(RelogTopLevelStatementList& node)
{
	linkRoot(node);

	for(auto&& statement : node.m_statements)
		pushStackAndVisit(statement);
}

void
RelogLinkNodeVisitor::visit(RelogIfConditional& node)
{
	link(node);

	pushStackAndVisit(node.m_condition);
	pushStackAndVisit(node.m_if_body);
	pushStackAndVisit(node.m_else_body);

	popStack();
}

void
RelogLinkNodeVisitor::visit(RelogSwitchConditional& node)
{
	link(node);

	pushStackAndVisit(node.m_switch_expr);
	for(auto&& case_stmt : node.m_cases)
		pushStackAndVisit(case_stmt);

	popStack();
}

void
RelogLinkNodeVisitor::visit(RelogSwitchCase& node)
{
	link(node);

	for(auto&& condition : node.m_conditions)
		pushStackAndVisit(condition);
	pushStackAndVisit(node.m_body);

	popStack();
}

void
RelogLinkNodeVisitor::visit(RelogWhileLoop& node)
{
	link(node);

	pushStackAndVisit(node.m_condition);
	pushStackAndVisit(node.m_body);

	popStack();
}

void
RelogLinkNodeVisitor::visit(RelogForLoop& node)
{
	link(node);

	pushStackAndVisit(node.m_intial_assingment);
	pushStackAndVisit(node.m_condition);
	pushStackAndVisit(node.m_repeating_assignment);
	pushStackAndVisit(node.m_body);

	popStack();
}

void
RelogLinkNodeVisitor::visit(RelogAtEvent& node)
{
	link(node);

	for(auto&& event : node.m_events)
		pushStackAndVisit(event);

	popStack();
}

void
RelogLinkNodeVisitor::visit(RelogAtEvery& node)
{
	link(node);

	for(auto&& event : node.m_events)
		pushStackAndVisit(event);
	pushStackAndVisit(node.m_body);

	popStack();
}

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wsuggest-attribute=noreturn"
void
RelogLinkNodeVisitor::visit(RelogAtEventSpecifier& node)
{
	std::abort(); // Nodes of this type will not be instanced

	link(node);

	popStack();
}
#pragma GCC diagnostic pop

void
RelogLinkNodeVisitor::visit(RelogAtEventSpecifierSignal& node)
{
	link(node);

	pushStackAndVisit(node.m_signal);

	popStack();
}

void
RelogLinkNodeVisitor::visit(RelogAtEventSpecifierSignalEdge& node)
{
	link(node);

	pushStackAndVisit(node.m_signal);

	popStack();
}

void
RelogLinkNodeVisitor::visit(RelogAtEventSpecifierInit& node)
{
	link(node);

	popStack();
}

void
RelogLinkNodeVisitor::visit(RelogAtEventSpecifierAuto& node)
{
	link(node);

	popStack();
}

void
RelogLinkNodeVisitor::visit(RelogRepeat& node)
{
	link(node);

	pushStackAndVisit(node.m_repeat_expr);
	pushStackAndVisit(node.m_body);

	popStack();
}

void
RelogLinkNodeVisitor::visit(RelogGenerate& node)
{
	link(node);

	pushStackAndVisit(node.m_genvar);
	pushStackAndVisit(node.m_body);

	popStack();
}

void
RelogLinkNodeVisitor::visit(RelogModuleInstantiation& node)
{
	link(node);

	pushStackAndVisit(node.m_module_identifier);
	pushStackAndVisit(node.m_instance_identifier);
	for(auto&& parameter : node.m_parameters)
		pushStackAndVisit(parameter);
	for(auto&& connection : node.m_connections)
		pushStackAndVisit(connection);

	popStack();
}

void
RelogLinkNodeVisitor::visit(RelogModuleParameterNamed& node)
{
	link(node);

	pushStackAndVisit(node.m_identifier);
	pushStackAndVisit(node.m_expr);

	popStack();
}

void
RelogLinkNodeVisitor::visit(RelogModuleConnectionNamed& node)
{
	link(node);

	pushStackAndVisit(node.m_identifier);
	pushStackAndVisit(node.m_expr);

	popStack();
}

void
RelogLinkNodeVisitor::visit(RelogDelayStatement& node)
{
	link(node);

	pushStackAndVisit(node.m_delay);
	pushStackAndVisit(node.m_body);

	popStack();
}

void
RelogLinkNodeVisitor::visit(RelogDeclarationList& node)
{
	link(node);

	pushStackAndVisit(node.m_type);
	if(node.m_range.has_value())
	{
		pushStackAndVisit(node.m_range.value().first);
		pushStackAndVisit(node.m_range.value().second);
	}
	for(auto&& declaration : node.m_declarations)
		pushStackAndVisit(declaration);

	popStack();
}

void
RelogLinkNodeVisitor::visit(RelogAssignment& node)
{
	link(node);

	pushStackAndVisit(node.m_lvalue);
	pushStackAndVisit(node.m_expr);

	popStack();
}

void
RelogLinkNodeVisitor::visit(RelogLoopAssignment& node)
{
	link(node);

	pushStackAndVisit(node.m_lvalue);
	pushStackAndVisit(node.m_expr);

	popStack();
}

void
RelogLinkNodeVisitor::visit(RelogDeclarationAssignment& node)
{
	link(node);

	pushStackAndVisit(node.m_lvalue);
	pushStackAndVisit(node.m_expr);

	popStack();
}

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wsuggest-attribute=noreturn"
void
RelogLinkNodeVisitor::visit(RelogSelect& node)
{
	std::abort(); // Nodes of this type will not be instanced

	pushStackAndVisit(node.m_target);

	popStack();
}
#pragma GCC diagnostic pop

void
RelogLinkNodeVisitor::visit(RelogBitSelect& node)
{
	link(node);

	pushStackAndVisit(node.m_target);
	pushStackAndVisit(node.m_expr);

	popStack();
}

void
RelogLinkNodeVisitor::visit(RelogPartSelect& node)
{
	link(node);

	pushStackAndVisit(node.m_target);
	pushStackAndVisit(node.m_range.first);
	pushStackAndVisit(node.m_range.second);

	popStack();
}

void
RelogLinkNodeVisitor::visit(RelogConcatenation& node)
{
	link(node);

	for(auto&& target : node.m_targets)
		pushStackAndVisit(target);

	popStack();
}

void
RelogLinkNodeVisitor::visit(RelogReplication& node)
{
	link(node);

	pushStackAndVisit(node.m_replication_expr);
	for(auto&& target : node.m_targets)
		pushStackAndVisit(target);

	popStack();
}

void
RelogLinkNodeVisitor::visit(RelogModifiedValue& node)
{
	link(node);

	pushStackAndVisit(node.m_modifier);
	pushStackAndVisit(node.m_value);

	popStack();
}

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wsuggest-attribute=noreturn"
void
RelogLinkNodeVisitor::visit(RelogValueModifier& node)
{
	std::abort(); // Nodes of this type will not be instanced

	link(node);

	popStack();
}
#pragma GCC diagnostic pop

void
RelogLinkNodeVisitor::visit(RelogValueModifierDelay& node)
{
	link(node);

	pushStackAndVisit(node.m_delay);

	popStack();
}

void
RelogLinkNodeVisitor::visit(RelogValueModifierRepeated& node)
{
	link(node);

	pushStackAndVisit(node.m_repeat_expr);
	pushStackAndVisit(node.m_modifier);

	popStack();
}

void
RelogLinkNodeVisitor::visit(RelogValueModifierAtEventSpecifierList& node)
{
	link(node);

	for(auto&& event : node.m_events)
		pushStackAndVisit(event);

	popStack();
}

void
RelogLinkNodeVisitor::visit(RelogUnaryOperator& node)
{
	link(node);

	pushStackAndVisit(node.m_operand);

	popStack();
}

void
RelogLinkNodeVisitor::visit(RelogBinaryOperator& node)
{
	link(node);

	pushStackAndVisit(node.m_operand1);
	pushStackAndVisit(node.m_operand2);

	popStack();
}

void
RelogLinkNodeVisitor::visit(RelogTernaryConditional& node)
{
	link(node);

	pushStackAndVisit(node.m_condition);
	pushStackAndVisit(node.m_if_expr);
	pushStackAndVisit(node.m_else_expr);

	popStack();
}

void
RelogLinkNodeVisitor::visit(RelogIdentifier& node)
{
	link(node);

	popStack();
}

void
RelogLinkNodeVisitor::visit(RelogNumberUnsigned& node)
{
	link(node);

	popStack();
}

void
RelogLinkNodeVisitor::visit(RelogNumberBased& node)
{
	link(node);

	popStack();
}

void
RelogLinkNodeVisitor::visit(RelogNumberReal& node)
{
	link(node);

	popStack();
}

void
RelogLinkNodeVisitor::visit(RelogString& node)
{
	link(node);

	popStack();
}

} // namespace librelog::ast
