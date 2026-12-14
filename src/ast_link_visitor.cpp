#include "librelog/ast_link_visitor.hpp"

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

void
RelogLinkNodeVisitor::visit(RelogModuleDeclaration& node)
{
	link(node);

	node.m_identifier->admit(*this);
	for(auto&& parameter : node.m_parameters)
		parameter->admit(*this);
	for(auto&& connection : node.m_connections)
		connection->admit(*this);

	popStack();
}

void
RelogLinkNodeVisitor::visit(RelogModuleDefinition& node)
{
	link(node);

	node.m_identifier->admit(*this);
	for(auto&& parameter : node.m_parameters)
		parameter->admit(*this);
	for(auto&& connection : node.m_connections)
		connection->admit(*this);
	node.m_body->admit(*this);

	popStack();
}

void
RelogLinkNodeVisitor::visit(RelogModuleParameterDeclaration& node)
{
	link(node);

	node.m_identifier->admit(*this);
	node.m_default_expr->admit(*this);

	popStack();
}

void
RelogLinkNodeVisitor::visit(RelogModuleConnectionDeclaration& node)
{
	link(node);

	node.m_type->admit(*this);
	if(node.m_range.has_value())
	{
		node.m_range.value().first->admit(*this);
		node.m_range.value().second->admit(*this);
	}
	node.m_identifier->admit(*this);

	popStack();
}

void
RelogLinkNodeVisitor::visit(RelogModuleConnectionDeclarationAssignment& node)
{
	link(node);

	node.m_type->admit(*this);
	if(node.m_range.has_value())
	{
		node.m_range.value().first->admit(*this);
		node.m_range.value().second->admit(*this);
	}
	node.m_identifier->admit(*this);
	node.m_expr->admit(*this);

	popStack();
}

void
RelogLinkNodeVisitor::visit(RelogStatementList& node)
{
	link(node);

	for(auto&& statement : node.m_statements)
		statement->admit(*this);

	popStack();
}

void
RelogLinkNodeVisitor::visit(RelogTopLevelStatementList& node)
{
	linkRoot(node);

	for(auto&& statement : node.m_statements)
		statement->admit(*this);
}

void
RelogLinkNodeVisitor::visit(RelogIfConditional& node)
{
	link(node);

	node.m_condition->admit(*this);
	node.m_if_body->admit(*this);
	node.m_else_body->admit(*this);

	popStack();
}

void
RelogLinkNodeVisitor::visit(RelogSwitchConditional& node)
{
	link(node);

	node.m_switch_expr->admit(*this);
	for(auto&& case_stmt : node.m_cases)
		case_stmt->admit(*this);

	popStack();
}

void
RelogLinkNodeVisitor::visit(RelogSwitchCase& node)
{
	link(node);

	for(auto&& condition : node.m_conditions)
		condition->admit(*this);
	node.m_body->admit(*this);

	popStack();
}

void
RelogLinkNodeVisitor::visit(RelogWhileLoop& node)
{
	link(node);

	node.m_condition->admit(*this);
	node.m_body->admit(*this);

	popStack();
}

void
RelogLinkNodeVisitor::visit(RelogForLoop& node)
{
	link(node);

	node.m_intial_assingment->admit(*this);
	node.m_condition->admit(*this);
	node.m_repeating_assignment->admit(*this);
	node.m_body->admit(*this);

	popStack();
}

void
RelogLinkNodeVisitor::visit(RelogAtEvent& node)
{
	link(node);

	for(auto&& event : node.m_events)
		event->admit(*this);

	popStack();
}

void
RelogLinkNodeVisitor::visit(RelogAtEvery& node)
{
	link(node);

	for(auto&& event : node.m_events)
		event->admit(*this);
	node.m_body->admit(*this);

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

	node.m_signal->admit(*this);

	popStack();
}

void
RelogLinkNodeVisitor::visit(RelogAtEventSpecifierSignalEdge& node)
{
	link(node);

	node.m_signal->admit(*this);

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

	node.m_repeat_expr->admit(*this);
	node.m_body->admit(*this);

	popStack();
}

void
RelogLinkNodeVisitor::visit(RelogGenerate& node)
{
	link(node);

	node.m_genvar->admit(*this);
	node.m_body->admit(*this);

	popStack();
}

void
RelogLinkNodeVisitor::visit(RelogModuleInstantiation& node)
{
	link(node);

	node.m_module_identifier->admit(*this);
	node.m_instance_identifier->admit(*this);
	for(auto&& parameter : node.m_parameters)
		parameter->admit(*this);
	for(auto&& connection : node.m_connections)
		connection->admit(*this);

	popStack();
}

void
RelogLinkNodeVisitor::visit(RelogModuleParameterNamed& node)
{
	link(node);

	node.m_identifier->admit(*this);
	node.m_expr->admit(*this);

	popStack();
}

void
RelogLinkNodeVisitor::visit(RelogModuleConnectionNamed& node)
{
	link(node);

	node.m_identifier->admit(*this);
	node.m_expr->admit(*this);

	popStack();
}

void
RelogLinkNodeVisitor::visit(RelogDelayStatement& node)
{
	link(node);

	node.m_delay->admit(*this);
	node.m_body->admit(*this);

	popStack();
}

void
RelogLinkNodeVisitor::visit(RelogDeclarationList& node)
{
	link(node);

	node.m_type->admit(*this);
	if(node.m_range.has_value())
	{
		node.m_range.value().first->admit(*this);
		node.m_range.value().second->admit(*this);
	}
	for(auto&& declaration : node.m_declarations)
		declaration->admit(*this);

	popStack();
}

void
RelogLinkNodeVisitor::visit(RelogAssignment& node)
{
	link(node);

	node.m_lvalue->admit(*this);
	node.m_expr->admit(*this);

	popStack();
}

void
RelogLinkNodeVisitor::visit(RelogLoopAssignment& node)
{
	link(node);

	node.m_lvalue->admit(*this);
	node.m_expr->admit(*this);

	popStack();
}

void
RelogLinkNodeVisitor::visit(RelogDeclarationAssignment& node)
{
	link(node);

	node.m_lvalue->admit(*this);
	node.m_expr->admit(*this);

	popStack();
}

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wsuggest-attribute=noreturn"
void
RelogLinkNodeVisitor::visit(RelogSelect& node)
{
	std::abort(); // Nodes of this type will not be instanced

	node.m_target->admit(*this);

	popStack();
}
#pragma GCC diagnostic pop

void
RelogLinkNodeVisitor::visit(RelogBitSelect& node)
{
	link(node);

	node.m_target->admit(*this);
	node.m_expr->admit(*this);

	popStack();
}

void
RelogLinkNodeVisitor::visit(RelogPartSelect& node)
{
	link(node);

	node.m_target->admit(*this);
	node.m_range.first->admit(*this);
	node.m_range.second->admit(*this);

	popStack();
}

void
RelogLinkNodeVisitor::visit(RelogConcatenation& node)
{
	link(node);

	for(auto&& target : node.m_targets)
		target->admit(*this);

	popStack();
}

void
RelogLinkNodeVisitor::visit(RelogReplication& node)
{
	link(node);

	node.m_replication_expr->admit(*this);
	for(auto&& target : node.m_targets)
		target->admit(*this);

	popStack();
}

void
RelogLinkNodeVisitor::visit(RelogModifiedValue& node)
{
	link(node);

	node.m_modifier->admit(*this);
	node.m_value->admit(*this);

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

	node.m_delay->admit(*this);

	popStack();
}

void
RelogLinkNodeVisitor::visit(RelogValueModifierRepeated& node)
{
	link(node);

	node.m_repeat_expr->admit(*this);
	node.m_modifier->admit(*this);

	popStack();
}

void
RelogLinkNodeVisitor::visit(RelogValueModifierAtEventSpecifierList& node)
{
	link(node);

	for(auto&& event : node.m_events)
		event->admit(*this);

	popStack();
}

void
RelogLinkNodeVisitor::visit(RelogUnaryOperator& node)
{
	link(node);

	node.m_operand->admit(*this);

	popStack();
}

void
RelogLinkNodeVisitor::visit(RelogBinaryOperator& node)
{
	link(node);

	node.m_operand1->admit(*this);
	node.m_operand2->admit(*this);

	popStack();
}

void
RelogLinkNodeVisitor::visit(RelogTernaryConditional& node)
{
	link(node);

	node.m_condition->admit(*this);
	node.m_if_expr->admit(*this);
	node.m_else_expr->admit(*this);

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
