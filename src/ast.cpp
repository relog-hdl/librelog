#include "librelog/ast.hpp"

#include <cassert>

namespace librelog::ast
{

std::shared_ptr<IRelogNode> shared_nullptr = nullptr;

// clang-format off
RelogPrintNodeVisitor::RelogPrintNodeVisitor(
	std::ostream& o
) :
	m_o(o)
// clang-format on
{
}

void
RelogPrintNodeVisitor::visit(RelogModuleDeclaration& node)
{
	printTabs();
	m_o << "RelogModuleDeclaration" << '\n';

	pushTab();

	node.m_identifier->admit(*this);
	for(auto&& parameter : node.m_parameters)
		parameter->admit(*this);
	for(auto&& connection : node.m_connections)
		connection->admit(*this);

	popTab();
}

void
RelogPrintNodeVisitor::visit(RelogModuleDefinition& node)
{
	printTabs();
	m_o << "RelogModuleDefinition" << '\n';

	pushTab();

	node.m_identifier->admit(*this);
	for(auto&& parameter : node.m_parameters)
		parameter->admit(*this);
	for(auto&& connection : node.m_connections)
		connection->admit(*this);
	node.m_body->admit(*this);

	popTab();
}

void
RelogPrintNodeVisitor::visit(RelogModuleParameterDeclaration& node)
{
	printTabs();
	m_o << "RelogModuleParameterDeclaration" << '\n';

	pushTab();

	node.m_identifier->admit(*this);
	node.m_default_expr->admit(*this);

	popTab();
}

void
RelogPrintNodeVisitor::visit(RelogModuleConnectionDeclaration& node)
{
	printTabs();
	m_o << "RelogModuleConnectionDeclaration" << '\n';

	pushTab();

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wswitch-default"
	switch(node.m_direction)
	{
		case RelogModuleConnectionDeclaration::ConnectionDirection::IN:
			printTabs();
			m_o << "IN" << '\n';
			break;
		case RelogModuleConnectionDeclaration::ConnectionDirection::OUT:
			printTabs();
			m_o << "OUT" << '\n';
			break;
		case RelogModuleConnectionDeclaration::ConnectionDirection::IO:
			printTabs();
			m_o << "IO" << '\n';
			break;
	}
#pragma GCC diagnostic pop
	node.m_type->admit(*this);
	if(node.m_range.has_value())
	{
		node.m_range.value().first->admit(*this);
		node.m_range.value().second->admit(*this);
	}
	node.m_identifier->admit(*this);

	popTab();
}

void
RelogPrintNodeVisitor::visit(RelogModuleConnectionDeclarationAssignment& node)
{
	printTabs();
	m_o << "RelogModuleConnectionDeclarationAssignment" << '\n';

	pushTab();

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wswitch-default"
	switch(node.m_direction)
	{
		case RelogModuleConnectionDeclaration::ConnectionDirection::IN:
			printTabs();
			m_o << "IN" << '\n';
			break;
		case RelogModuleConnectionDeclaration::ConnectionDirection::OUT:
			printTabs();
			m_o << "OUT" << '\n';
			break;
		case RelogModuleConnectionDeclaration::ConnectionDirection::IO:
			printTabs();
			m_o << "IO" << '\n';
			break;
	}
#pragma GCC diagnostic pop
	node.m_type->admit(*this);
	if(node.m_range.has_value())
	{
		node.m_range.value().first->admit(*this);
		node.m_range.value().second->admit(*this);
	}
	node.m_identifier->admit(*this);
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wswitch-default"
	switch(node.m_assignment_type)
	{
		case RelogModuleConnectionDeclarationAssignment::AssignmentType::CONTINOUS:
			printTabs();
			m_o << "CONTINOUS" << '\n';
			break;
		case RelogModuleConnectionDeclarationAssignment::AssignmentType::BLOCKING:
			printTabs();
			m_o << "BLOCKING" << '\n';
			break;
		case RelogModuleConnectionDeclarationAssignment::AssignmentType::NON_BLOCKING:
			printTabs();
			m_o << "NON_BLOCKING" << '\n';
			break;
	}
#pragma GCC diagnostic pop
	node.m_expr->admit(*this);

	popTab();
}

void
RelogPrintNodeVisitor::visit(RelogStatementList& node)
{
	printTabs();
	m_o << "RelogStatementList" << '\n';

	pushTab();

	for(auto&& statement : node.m_statements)
		statement->admit(*this);

	popTab();
}

void
RelogPrintNodeVisitor::visit(RelogTopLevelStatementList& node)
{
	printTabs();
	m_o << "RelogTopLevelStatementList" << '\n';

	pushTab();

	for(auto&& statement : node.m_statements)
		statement->admit(*this);

	popTab();
}

void
RelogPrintNodeVisitor::visit(RelogIfConditional& node)
{
	printTabs();
	m_o << "RelogIfConditional" << '\n';

	pushTab();

	node.m_condition->admit(*this);
	node.m_if_body->admit(*this);
	node.m_else_body->admit(*this);

	popTab();
}

void
RelogPrintNodeVisitor::visit(RelogSwitchConditional& node)
{
	printTabs();
	m_o << "RelogSwitchConditional" << '\n';

	pushTab();

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wswitch-default"
	switch(node.m_switch_type)
	{
		case RelogSwitchConditional::SwitchType::SWITCH:
			printTabs();
			m_o << "SWITCH" << '\n';
			break;
		case RelogSwitchConditional::SwitchType::ZSWITCH:
			printTabs();
			m_o << "ZSWITCH" << '\n';
			break;
		case RelogSwitchConditional::SwitchType::XSWITCH:
			printTabs();
			m_o << "XSWITCH" << '\n';
			break;
	}
#pragma GCC diagnostic pop
	node.m_switch_expr->admit(*this);
	for(auto&& case_st : node.m_cases)
		case_st->admit(*this);

	popTab();
}

void
RelogPrintNodeVisitor::visit(RelogSwitchCase& node)
{
	printTabs();
	m_o << "RelogSwitchCase" << '\n';

	pushTab();

	for(auto&& condition : node.m_conditions)
		condition->admit(*this);
	node.m_body->admit(*this);

	popTab();
}

void
RelogPrintNodeVisitor::visit(RelogWhileLoop& node)
{
	printTabs();
	m_o << "RelogWhileLoop" << '\n';

	pushTab();

	printTabs();
	m_o << "is_do_while: " << (node.m_is_do_while ? "TRUE" : "FALSE") << '\n';
	node.m_condition->admit(*this);
	node.m_body->admit(*this);

	popTab();
}

void
RelogPrintNodeVisitor::visit(RelogForLoop& node)
{
	printTabs();
	m_o << "RelogForLoop" << '\n';

	pushTab();

	node.m_intial_assingment->admit(*this);
	node.m_condition->admit(*this);
	node.m_repeating_assignment->admit(*this);
	node.m_body->admit(*this);

	popTab();
}

void
RelogPrintNodeVisitor::visit(RelogAtEvent& node)
{
	printTabs();
	m_o << "RelogAtEvent" << '\n';

	pushTab();

	for(auto&& event : node.m_events)
		event->admit(*this);

	popTab();
}

void
RelogPrintNodeVisitor::visit(RelogAtEvery& node)
{
	printTabs();
	m_o << "RelogAtEvery" << '\n';

	pushTab();

	for(auto&& event : node.m_events)
		event->admit(*this);
	node.m_body->admit(*this);

	popTab();
}

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wunused-parameter"
void
RelogPrintNodeVisitor::visit(RelogAtEventSpecifier& node)
{
	printTabs();
	m_o << "RelogAtEventSpecifier" << '\n';
}
#pragma GCC diagnostic pop

void
RelogPrintNodeVisitor::visit(RelogAtEventSpecifierSignal& node)
{
	printTabs();
	m_o << "RelogAtEventSpecifierSignal" << '\n';

	pushTab();

	node.m_signal->admit(*this);

	popTab();
}

void
RelogPrintNodeVisitor::visit(RelogAtEventSpecifierSignalEdge& node)
{
	printTabs();
	m_o << "RelogAtEventSpecifierSignalEdge" << '\n';

	pushTab();

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wswitch-default"
	switch(node.m_edge_type)
	{
		case RelogAtEventSpecifierSignalEdge::EdgeType::RISE:
			printTabs();
			m_o << "RISE" << '\n';
			break;
		case RelogAtEventSpecifierSignalEdge::EdgeType::FALL:
			printTabs();
			m_o << "FALL" << '\n';
			break;
		case RelogAtEventSpecifierSignalEdge::EdgeType::EDGE_01:
			printTabs();
			m_o << "EDGE_01" << '\n';
			break;
		case RelogAtEventSpecifierSignalEdge::EdgeType::EDGE_10:
			printTabs();
			m_o << "EDGE_10" << '\n';
			break;
		case RelogAtEventSpecifierSignalEdge::EdgeType::EDGE_0x:
			printTabs();
			m_o << "EDGE_0x" << '\n';
			break;
		case RelogAtEventSpecifierSignalEdge::EdgeType::EDGE_1x:
			printTabs();
			m_o << "EDGE_1x" << '\n';
			break;
		case RelogAtEventSpecifierSignalEdge::EdgeType::EDGE_x1:
			printTabs();
			m_o << "EDGE_x1" << '\n';
			break;
		case RelogAtEventSpecifierSignalEdge::EdgeType::EDGE_x0:
			printTabs();
			m_o << "EDGE_x0" << '\n';
			break;
		case RelogAtEventSpecifierSignalEdge::EdgeType::EDGE_UNK:
			printTabs();
			m_o << "EDGE_UNK" << '\n';
			break;
	}
#pragma GCC diagnostic pop
	node.m_signal->admit(*this);

	popTab();
}

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wunused-parameter"
void
RelogPrintNodeVisitor::visit(RelogAtEventSpecifierInit& node)
{
	printTabs();
	m_o << "RelogAtEventSpecifierInit" << '\n';
}
#pragma GCC diagnostic pop

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wunused-parameter"
void
RelogPrintNodeVisitor::visit(RelogAtEventSpecifierAuto& node)
{
	printTabs();
	m_o << "RelogAtEventSpecifierAuto" << '\n';
}
#pragma GCC diagnostic pop

void
RelogPrintNodeVisitor::visit(RelogRepeat& node)
{
	printTabs();
	m_o << "RelogRepeat" << '\n';

	pushTab();

	node.m_repeat_expr->admit(*this);
	node.m_body->admit(*this);

	popTab();
}

void
RelogPrintNodeVisitor::visit(RelogGenerate& node)
{
	printTabs();
	m_o << "RelogGenerate" << '\n';

	pushTab();

	node.m_genvar->admit(*this);
	node.m_body->admit(*this);

	popTab();
}

void
RelogPrintNodeVisitor::visit(RelogModuleInstantiation& node)
{
	printTabs();
	m_o << "RelogModuleInstantiation" << '\n';

	pushTab();

	node.m_module_identifier->admit(*this);
	node.m_instance_identifier->admit(*this);
	for(auto&& parameter : node.m_parameters)
		parameter->admit(*this);
	for(auto&& connection : node.m_connections)
		connection->admit(*this);

	popTab();
}

void
RelogPrintNodeVisitor::visit(RelogModuleParameterNamed& node)
{
	printTabs();
	m_o << "RelogModuleParameterNamed" << '\n';

	pushTab();

	node.m_identifier->admit(*this);
	node.m_expr->admit(*this);

	popTab();
}

void
RelogPrintNodeVisitor::visit(RelogModuleConnectionNamed& node)
{
	printTabs();
	m_o << "RelogModuleConnectionNamed" << '\n';

	pushTab();

	node.m_identifier->admit(*this);
	node.m_expr->admit(*this);

	popTab();
}

void
RelogPrintNodeVisitor::visit(RelogDelayStatement& node)
{
	printTabs();
	m_o << "RelogDelayStatement" << '\n';

	pushTab();

	node.m_delay->admit(*this);
	node.m_body->admit(*this);

	popTab();
}

void
RelogPrintNodeVisitor::visit(RelogDeclarationList& node)
{
	printTabs();
	m_o << "RelogDeclarationList" << '\n';

	pushTab();

	node.m_type->admit(*this);
	if(node.m_range.has_value())
	{
		node.m_range.value().first->admit(*this);
		node.m_range.value().second->admit(*this);
	}
	for(auto&& declaration : node.m_declarations)
		declaration->admit(*this);

	popTab();
}

void
RelogPrintNodeVisitor::visit(RelogAssignment& node)
{
	printTabs();
	m_o << "RelogAssignment" << '\n';

	pushTab();

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wswitch-default"
	switch(node.m_assignment_type)
	{
		case RelogAssignment::AssignmentType::CONTINOUS:
			printTabs();
			m_o << "CONTINOUS" << '\n';
			break;
		case RelogAssignment::AssignmentType::BLOCKING:
			printTabs();
			m_o << "BLOCKING" << '\n';
			break;
		case RelogAssignment::AssignmentType::NON_BLOCKING:
			printTabs();
			m_o << "NON_BLOCKING" << '\n';
			break;
	}
#pragma GCC diagnostic pop
	node.m_lvalue->admit(*this);
	node.m_expr->admit(*this);

	popTab();
}

void
RelogPrintNodeVisitor::visit(RelogLoopAssignment& node)
{
	printTabs();
	m_o << "RelogLoopAssignment" << '\n';

	pushTab();

	node.m_lvalue->admit(*this);
	node.m_expr->admit(*this);

	popTab();
}

void
RelogPrintNodeVisitor::visit(RelogDeclarationAssignment& node)
{
	printTabs();
	m_o << "RelogDeclarationAssignment" << '\n';

	pushTab();

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wswitch-default"
	switch(node.m_assignment_type)
	{
		case RelogAssignment::AssignmentType::CONTINOUS:
			printTabs();
			m_o << "CONTINOUS" << '\n';
			break;
		case RelogAssignment::AssignmentType::BLOCKING:
			printTabs();
			m_o << "BLOCKING" << '\n';
			break;
		case RelogAssignment::AssignmentType::NON_BLOCKING:
			printTabs();
			m_o << "NON_BLOCKING" << '\n';
			break;
	}
#pragma GCC diagnostic pop
	node.m_lvalue->admit(*this);
	node.m_expr->admit(*this);

	popTab();
}

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wunused-parameter"
void
RelogPrintNodeVisitor::visit(RelogSelect& node)
{
	printTabs();
	m_o << "RelogSelect" << '\n';
}
#pragma GCC diagnostic pop

void
RelogPrintNodeVisitor::visit(RelogBitSelect& node)
{
	printTabs();
	m_o << "RelogBitSelect" << '\n';

	pushTab();

	node.m_target->admit(*this);
	node.m_expr->admit(*this);

	popTab();
}

void
RelogPrintNodeVisitor::visit(RelogPartSelect& node)
{
	printTabs();
	m_o << "RelogPartSelect" << '\n';

	pushTab();

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wswitch-default"
	switch(node.m_type)
	{
		case RelogPartSelect::PartSelectType::BASE_ASCENDING:
			printTabs();
			m_o << "BASE_ASCENDING" << '\n';
			break;
		case RelogPartSelect::PartSelectType::BASE_DESCENDING:
			printTabs();
			m_o << "BASE_DESCENDING" << '\n';
			break;
		case RelogPartSelect::PartSelectType::CONSTANT:
			printTabs();
			m_o << "CONSTANT" << '\n';
			break;
	}
#pragma GCC diagnostic pop

	node.m_target->admit(*this);
	node.m_range.first->admit(*this);
	node.m_range.second->admit(*this);

	popTab();
}

void
RelogPrintNodeVisitor::visit(RelogConcatenation& node)
{
	printTabs();
	m_o << "RelogConcatenation" << '\n';

	pushTab();

	for(auto&& target : node.m_targets)
		target->admit(*this);

	popTab();
}

void
RelogPrintNodeVisitor::visit(RelogReplication& node)
{
	printTabs();
	m_o << "RelogReplication" << '\n';

	pushTab();

	node.m_replication_expr->admit(*this);
	for(auto&& target : node.m_targets)
		target->admit(*this);

	popTab();
}

void
RelogPrintNodeVisitor::visit(RelogModifiedValue& node)
{
	printTabs();
	m_o << "RelogModifiedValue" << '\n';

	pushTab();

	node.m_modifier->admit(*this);
	node.m_value->admit(*this);

	popTab();
}

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wunused-parameter"
void
RelogPrintNodeVisitor::visit(RelogValueModifier& node)
{
	printTabs();
	m_o << "RelogValueModifier" << '\n';
}
#pragma GCC diagnostic pop

void
RelogPrintNodeVisitor::visit(RelogValueModifierDelay& node)
{
	printTabs();
	m_o << "RelogValueModifierDelay" << '\n';

	pushTab();

	node.m_delay->admit(*this);

	popTab();
}

void
RelogPrintNodeVisitor::visit(RelogValueModifierRepeated& node)
{
	printTabs();
	m_o << "RelogValueModifierRepeated" << '\n';

	pushTab();

	node.m_repeat_expr->admit(*this);
	node.m_modifier->admit(*this);

	popTab();
}

void
RelogPrintNodeVisitor::visit(RelogValueModifierAtEventSpecifierList& node)
{
	printTabs();
	m_o << "RelogValueModifierAtEventSpecifierList" << '\n';

	pushTab();

	for(auto&& event : node.m_events)
		event->admit(*this);

	popTab();
}

void
RelogPrintNodeVisitor::visit(RelogUnaryOperator& node)
{
	printTabs();
	m_o << "RelogUnaryOperator" << '\n';

	pushTab();

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wswitch-default"
	switch(node.m_op_type)
	{
		case RelogUnaryOperator::OperatorType::PLUS:
			printTabs();
			m_o << "PLUS" << '\n';
			break;
		case RelogUnaryOperator::OperatorType::MINUS:
			printTabs();
			m_o << "MINUS" << '\n';
			break;
		case RelogUnaryOperator::OperatorType::LOGICAL_NEGATION:
			printTabs();
			m_o << "LOGICAL_NEGATION" << '\n';
			break;
		case RelogUnaryOperator::OperatorType::BITWISE_NEGATION:
			printTabs();
			m_o << "BITWISE_NEGATION" << '\n';
			break;
		case RelogUnaryOperator::OperatorType::REDUCTION_AND:
			printTabs();
			m_o << "REDUCTION_AND" << '\n';
			break;
		case RelogUnaryOperator::OperatorType::REDUCTION_NAND:
			printTabs();
			m_o << "REDUCTION_NAND" << '\n';
			break;
		case RelogUnaryOperator::OperatorType::REDUCTION_OR:
			printTabs();
			m_o << "REDUCTION_OR" << '\n';
			break;
		case RelogUnaryOperator::OperatorType::REDUCTION_NOR:
			printTabs();
			m_o << "REDUCTION_NOR" << '\n';
			break;
		case RelogUnaryOperator::OperatorType::REDUCTION_XOR:
			printTabs();
			m_o << "REDUCTION_XOR" << '\n';
			break;
		case RelogUnaryOperator::OperatorType::REDUCTION_XNOR:
			printTabs();
			m_o << "REDUCTION_XNOR" << '\n';
			break;
	}
#pragma GCC diagnostic pop
	node.m_operand->admit(*this);

	popTab();
}

void
RelogPrintNodeVisitor::visit(RelogBinaryOperator& node)
{
	printTabs();
	m_o << "RelogBinaryOperator" << '\n';

	pushTab();

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wswitch-default"
	switch(node.m_op_type)
	{
		case RelogBinaryOperator::OperatorType::PLUS:
			printTabs();
			m_o << "PLUS" << '\n';
			break;
		case RelogBinaryOperator::OperatorType::MINUS:
			printTabs();
			m_o << "MINUS" << '\n';
			break;
		case RelogBinaryOperator::OperatorType::MULTIPLY:
			printTabs();
			m_o << "MULTIPLY" << '\n';
			break;
		case RelogBinaryOperator::OperatorType::DIVIDE:
			printTabs();
			m_o << "DIVIDE" << '\n';
			break;
		case RelogBinaryOperator::OperatorType::MODULUS:
			printTabs();
			m_o << "MODULUS" << '\n';
			break;
		case RelogBinaryOperator::OperatorType::EQUALS:
			printTabs();
			m_o << "EQUALS" << '\n';
			break;
		case RelogBinaryOperator::OperatorType::NOT_EQUALS:
			printTabs();
			m_o << "NOT_EQUALS" << '\n';
			break;
		case RelogBinaryOperator::OperatorType::LOGICAL_AND:
			printTabs();
			m_o << "LOGICAL_AND" << '\n';
			break;
		case RelogBinaryOperator::OperatorType::LOGICAL_OR:
			printTabs();
			m_o << "LOGICAL_OR" << '\n';
			break;
		case RelogBinaryOperator::OperatorType::LESS_THAN:
			printTabs();
			m_o << "LESS_THAN" << '\n';
			break;
		case RelogBinaryOperator::OperatorType::LESS_THAN_OR_EQ:
			printTabs();
			m_o << "LESS_THAN_OR_EQ" << '\n';
			break;
		case RelogBinaryOperator::OperatorType::GREATER_THAN:
			printTabs();
			m_o << "GREATER_THAN" << '\n';
			break;
		case RelogBinaryOperator::OperatorType::GREATER_THAN_OR_EQ:
			printTabs();
			m_o << "GREATER_THAN_OR_EQ" << '\n';
			break;
		case RelogBinaryOperator::OperatorType::BITWISE_AND:
			printTabs();
			m_o << "BITWISE_AND" << '\n';
			break;
		case RelogBinaryOperator::OperatorType::BITWISE_OR:
			printTabs();
			m_o << "BITWISE_OR" << '\n';
			break;
		case RelogBinaryOperator::OperatorType::BITWISE_XOR:
			printTabs();
			m_o << "BITWISE_XOR" << '\n';
			break;
		case RelogBinaryOperator::OperatorType::BITWISE_XNOR:
			printTabs();
			m_o << "BITWISE_XNOR" << '\n';
			break;
		case RelogBinaryOperator::OperatorType::LOGICAL_SHIFT_RIGHT:
			printTabs();
			m_o << "LOGICAL_SHIFT_RIGHT" << '\n';
			break;
		case RelogBinaryOperator::OperatorType::LOGICAL_SHIFT_LEFT:
			printTabs();
			m_o << "LOGICAL_SHIFT_LEFT" << '\n';
			break;
		case RelogBinaryOperator::OperatorType::ARITHMETIC_SHIFT_RIGHT:
			printTabs();
			m_o << "ARITHMETIC_SHIFT_RIGHT" << '\n';
			break;
		case RelogBinaryOperator::OperatorType::ARITHMETIC_SHIFT_LEFT:
			printTabs();
			m_o << "ARITHMETIC_SHIFT_LEFT" << '\n';
			break;
	}
#pragma GCC diagnostic pop
	node.m_operand1->admit(*this);
	node.m_operand2->admit(*this);

	popTab();
}

void
RelogPrintNodeVisitor::visit(RelogTernaryConditional& node)
{
	printTabs();
	m_o << "RelogTernaryConditional" << '\n';

	pushTab();

	node.m_condition->admit(*this);
	node.m_if_expr->admit(*this);
	node.m_else_expr->admit(*this);

	popTab();
}

void
RelogPrintNodeVisitor::visit(RelogIdentifier& node)
{
	printTabs();
	m_o << "RelogIdentifier" << '\n';

	pushTab();

	printTabs();
	m_o << node.m_identifier << '\n';

	popTab();
}

void
RelogPrintNodeVisitor::visit(RelogNumberUnsigned& node)
{
	printTabs();
	m_o << "RelogNumberUnsigned" << '\n';

	pushTab();

	printTabs();
	m_o << node.m_number << '\n';

	popTab();
}

void
RelogPrintNodeVisitor::visit(RelogNumberBased& node)
{
	printTabs();
	m_o << "RelogNumberBased" << '\n';

	pushTab();

	printTabs();
	m_o << node.m_bit_count << '\'' << node.m_base << node.m_number << '\n';

	popTab();
}

void
RelogPrintNodeVisitor::visit(RelogNumberReal& node)
{
	printTabs();
	m_o << "RelogNumberReal" << '\n';

	pushTab();

	printTabs();
	m_o << node.m_number << '\n';

	popTab();
}

void
RelogPrintNodeVisitor::visit(RelogString& node)
{
	printTabs();
	m_o << "RelogString" << '\n';

	pushTab();

	printTabs();
	m_o << node.m_string << '\n';

	popTab();
}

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

LIBRELOG_AST_NODE_GET_TYPE_FUNCTION(IRelogNode);

LIBRELOG_AST_NODE_ADMIT_VISITOR_FUNCTION(RelogModuleDeclaration);

LIBRELOG_AST_NODE_GET_TYPE_FUNCTION(RelogModuleDeclaration);

// clang-format off
RelogModuleDeclaration::RelogModuleDeclaration(
	std::shared_ptr<IRelogNode> identifier,
	std::vector<std::shared_ptr<IRelogNode>> parameters,
	std::vector<std::shared_ptr<IRelogNode>> connections
) :
	m_identifier(identifier),
	m_parameters(parameters),
	m_connections(connections)
// clang-format on
{
}

LIBRELOG_AST_NODE_ADMIT_VISITOR_FUNCTION(RelogModuleDefinition);

LIBRELOG_AST_NODE_GET_TYPE_FUNCTION(RelogModuleDefinition);

// clang-format off
RelogModuleDefinition::RelogModuleDefinition(
	std::shared_ptr<IRelogNode> identifier,
	std::vector<std::shared_ptr<IRelogNode>> parameters,
	std::vector<std::shared_ptr<IRelogNode>> connections,
	std::shared_ptr<IRelogNode> body
) :
	m_identifier(identifier),
	m_parameters(parameters),
	m_connections(connections),
	m_body(body)
// clang-format on
{
}

LIBRELOG_AST_NODE_ADMIT_VISITOR_FUNCTION(RelogModuleParameterDeclaration);

LIBRELOG_AST_NODE_GET_TYPE_FUNCTION(RelogModuleParameterDeclaration);

// clang-format off
RelogModuleParameterDeclaration::RelogModuleParameterDeclaration(
	std::shared_ptr<IRelogNode> identifier,
	std::shared_ptr<IRelogNode> default_expr
) :
	m_identifier(identifier),
	m_default_expr(default_expr)
// clang-format on
{
}

LIBRELOG_AST_NODE_ADMIT_VISITOR_FUNCTION(RelogModuleConnectionDeclaration);

LIBRELOG_AST_NODE_GET_TYPE_FUNCTION(RelogModuleConnectionDeclaration);

// clang-format off
RelogModuleConnectionDeclaration::RelogModuleConnectionDeclaration(
	ConnectionDirection direction,
	std::shared_ptr<IRelogNode> type,
	std::optional<std::pair<std::shared_ptr<IRelogNode>, std::shared_ptr<IRelogNode>>> range,
	std::shared_ptr<IRelogNode> identifier
) :
	m_direction(direction),
	m_type(type),
	m_range(range),
	m_identifier(identifier)
// clang-format on
{
}

LIBRELOG_AST_NODE_ADMIT_VISITOR_FUNCTION(RelogModuleConnectionDeclarationAssignment);

LIBRELOG_AST_NODE_GET_TYPE_FUNCTION(RelogModuleConnectionDeclarationAssignment);

// clang-format off
RelogModuleConnectionDeclarationAssignment::RelogModuleConnectionDeclarationAssignment(
	ConnectionDirection direction,
	std::shared_ptr<IRelogNode> type,
	std::optional<
		std::pair<
			std::shared_ptr<IRelogNode>,
			std::shared_ptr<IRelogNode>
		>
	> range,
	std::shared_ptr<IRelogNode> identifier,
	AssignmentType assignment_type,
	std::shared_ptr<IRelogNode> expr
) :
	RelogModuleConnectionDeclaration(
		direction,
		type,
		range,
		identifier
	),
	m_assignment_type(assignment_type),
	m_expr(expr)
// clang-format on
{
}

LIBRELOG_AST_NODE_ADMIT_VISITOR_FUNCTION(RelogStatementList);

LIBRELOG_AST_NODE_GET_TYPE_FUNCTION(RelogStatementList);

LIBRELOG_AST_NODE_ADMIT_VISITOR_FUNCTION(RelogTopLevelStatementList);

LIBRELOG_AST_NODE_GET_TYPE_FUNCTION(RelogTopLevelStatementList);

LIBRELOG_AST_NODE_ADMIT_VISITOR_FUNCTION(RelogIfConditional);

LIBRELOG_AST_NODE_GET_TYPE_FUNCTION(RelogIfConditional);

// clang-format off
RelogIfConditional::RelogIfConditional(
	std::shared_ptr<IRelogNode> condition
) :
	m_condition(condition)
// clang-format on
{
}

LIBRELOG_AST_NODE_ADMIT_VISITOR_FUNCTION(RelogSwitchConditional);

LIBRELOG_AST_NODE_GET_TYPE_FUNCTION(RelogSwitchConditional);

// clang-format off
RelogSwitchConditional::RelogSwitchConditional(
	SwitchType switch_type,
	std::shared_ptr<IRelogNode> switch_expr
) :
	m_switch_type(switch_type),
	m_switch_expr(switch_expr)
// clang-format on
{
}

LIBRELOG_AST_NODE_ADMIT_VISITOR_FUNCTION(RelogSwitchCase);

LIBRELOG_AST_NODE_GET_TYPE_FUNCTION(RelogSwitchCase);

// clang-format off
RelogSwitchCase::RelogSwitchCase(
	std::vector<std::shared_ptr<IRelogNode>> conditions
) :
	m_conditions(conditions)
// clang-format on
{
}

RelogSwitchCase::RelogSwitchCase() {}

LIBRELOG_AST_NODE_ADMIT_VISITOR_FUNCTION(RelogWhileLoop);

LIBRELOG_AST_NODE_GET_TYPE_FUNCTION(RelogWhileLoop);

// clang-format off
RelogWhileLoop::RelogWhileLoop(
	std::shared_ptr<IRelogNode> condition
) :
	m_condition(condition)
// clang-format on
{
}

LIBRELOG_AST_NODE_ADMIT_VISITOR_FUNCTION(RelogForLoop);

LIBRELOG_AST_NODE_GET_TYPE_FUNCTION(RelogForLoop);

// clang-format off
RelogForLoop::RelogForLoop(
	std::shared_ptr<IRelogNode> intial_assingment,
	std::shared_ptr<IRelogNode> condition,
	std::shared_ptr<IRelogNode> repeating_assignment
) :
	m_intial_assingment(intial_assingment),
	m_condition(condition),
	m_repeating_assignment(repeating_assignment)
// clang-format on
{
}

LIBRELOG_AST_NODE_ADMIT_VISITOR_FUNCTION(RelogAtEvent);

LIBRELOG_AST_NODE_GET_TYPE_FUNCTION(RelogAtEvent);

// clang-format off
RelogAtEvent::RelogAtEvent(
	std::vector<std::shared_ptr<IRelogNode>> events
) :
	m_events(events)
// clang-format on
{
}

LIBRELOG_AST_NODE_ADMIT_VISITOR_FUNCTION(RelogAtEvery);

LIBRELOG_AST_NODE_GET_TYPE_FUNCTION(RelogAtEvery);

// clang-format off
RelogAtEvery::RelogAtEvery(
	std::vector<std::shared_ptr<IRelogNode>> events,
	std::shared_ptr<IRelogNode> body
) :
	m_events(events),
	m_body(body)
// clang-format on
{
}

LIBRELOG_AST_NODE_ADMIT_VISITOR_FUNCTION(RelogAtEventSpecifier);

LIBRELOG_AST_NODE_GET_TYPE_FUNCTION(RelogAtEventSpecifier);

LIBRELOG_AST_NODE_ADMIT_VISITOR_FUNCTION(RelogAtEventSpecifierSignal);

LIBRELOG_AST_NODE_GET_TYPE_FUNCTION(RelogAtEventSpecifierSignal);

// clang-format off
RelogAtEventSpecifierSignal::RelogAtEventSpecifierSignal(
	std::shared_ptr<IRelogNode> signal
) :
	m_signal(signal)
// clang-format on
{
}

LIBRELOG_AST_NODE_ADMIT_VISITOR_FUNCTION(RelogAtEventSpecifierSignalEdge);

LIBRELOG_AST_NODE_GET_TYPE_FUNCTION(RelogAtEventSpecifierSignalEdge);

// clang-format off
RelogAtEventSpecifierSignalEdge::RelogAtEventSpecifierSignalEdge(
	EdgeType edge_type,
	std::shared_ptr<IRelogNode> signal
) :
	RelogAtEventSpecifierSignal(signal),
	m_edge_type(edge_type)
// clang-format on
{
}

LIBRELOG_AST_NODE_ADMIT_VISITOR_FUNCTION(RelogAtEventSpecifierInit);

LIBRELOG_AST_NODE_GET_TYPE_FUNCTION(RelogAtEventSpecifierInit);

LIBRELOG_AST_NODE_ADMIT_VISITOR_FUNCTION(RelogAtEventSpecifierAuto);

LIBRELOG_AST_NODE_GET_TYPE_FUNCTION(RelogAtEventSpecifierAuto);

LIBRELOG_AST_NODE_ADMIT_VISITOR_FUNCTION(RelogRepeat);

LIBRELOG_AST_NODE_GET_TYPE_FUNCTION(RelogRepeat);

// clang-format off
RelogRepeat::RelogRepeat(
	std::shared_ptr<IRelogNode> repeat_expr
) :
	m_repeat_expr(repeat_expr)
// clang-format on
{
}

LIBRELOG_AST_NODE_ADMIT_VISITOR_FUNCTION(RelogGenerate);

LIBRELOG_AST_NODE_GET_TYPE_FUNCTION(RelogGenerate);

// clang-format off
RelogGenerate::RelogGenerate(
	std::shared_ptr<IRelogNode> genvar
) :
	m_genvar(genvar)
// clang-format on
{
}

LIBRELOG_AST_NODE_ADMIT_VISITOR_FUNCTION(RelogModuleInstantiation);

LIBRELOG_AST_NODE_GET_TYPE_FUNCTION(RelogModuleInstantiation);

// clang-format off
RelogModuleInstantiation::RelogModuleInstantiation(
	std::shared_ptr<IRelogNode> module_identifier,
	std::shared_ptr<IRelogNode> instance_identifier,
	std::vector<std::shared_ptr<IRelogNode>> parameters,
	std::vector<std::shared_ptr<IRelogNode>> connections
) :
	m_module_identifier(module_identifier),
	m_instance_identifier(instance_identifier),
	m_parameters(parameters),
	m_connections(connections)
// clang-format on
{
}

LIBRELOG_AST_NODE_ADMIT_VISITOR_FUNCTION(RelogModuleParameterNamed);

LIBRELOG_AST_NODE_GET_TYPE_FUNCTION(RelogModuleParameterNamed);

// clang-format off
RelogModuleParameterNamed::RelogModuleParameterNamed(
	std::shared_ptr<IRelogNode> identifier,
	std::shared_ptr<IRelogNode> expr
) :
	m_identifier(identifier),
	m_expr(expr)
// clang-format on
{
}

LIBRELOG_AST_NODE_ADMIT_VISITOR_FUNCTION(RelogModuleConnectionNamed);

LIBRELOG_AST_NODE_GET_TYPE_FUNCTION(RelogModuleConnectionNamed);

// clang-format off
RelogModuleConnectionNamed::RelogModuleConnectionNamed(
	std::shared_ptr<IRelogNode> identifier,
	std::shared_ptr<IRelogNode> expr
) :
	m_identifier(identifier),
	m_expr(expr)
// clang-format on
{
}

LIBRELOG_AST_NODE_ADMIT_VISITOR_FUNCTION(RelogDelayStatement);

LIBRELOG_AST_NODE_GET_TYPE_FUNCTION(RelogDelayStatement);

// clang-format off
RelogDelayStatement::RelogDelayStatement(
	std::shared_ptr<IRelogNode> delay,
	std::shared_ptr<IRelogNode> body
) :
	m_delay(delay),
	m_body(body)
// clang-format on
{
}

LIBRELOG_AST_NODE_ADMIT_VISITOR_FUNCTION(RelogDeclarationList);

LIBRELOG_AST_NODE_GET_TYPE_FUNCTION(RelogDeclarationList);

// clang-format off
RelogDeclarationList::RelogDeclarationList(
	std::shared_ptr<IRelogNode> type,
	std::optional<
		std::pair<
			std::shared_ptr<IRelogNode>,
			std::shared_ptr<IRelogNode>
		>
	> range,
	std::vector<std::shared_ptr<IRelogNode>> declarations
) :
	m_type(type),
	m_range(range),
	m_declarations(declarations)
// clang-format on
{
}

LIBRELOG_AST_NODE_ADMIT_VISITOR_FUNCTION(RelogAssignment);

LIBRELOG_AST_NODE_GET_TYPE_FUNCTION(RelogAssignment);

// clang-format off
RelogAssignment::RelogAssignment(
	AssignmentType assignment_type,
	std::shared_ptr<IRelogNode> lvalue,
	std::shared_ptr<IRelogNode> expr
) :
	m_assignment_type(assignment_type),
	m_lvalue(lvalue),
	m_expr(expr)
// clang-format on
{
}

LIBRELOG_AST_NODE_ADMIT_VISITOR_FUNCTION(RelogLoopAssignment);

LIBRELOG_AST_NODE_GET_TYPE_FUNCTION(RelogLoopAssignment);

// clang-format off
RelogLoopAssignment::RelogLoopAssignment(
	std::shared_ptr<IRelogNode> lvalue,
	std::shared_ptr<IRelogNode> expr
) :
	RelogAssignment(
		AssignmentType::BLOCKING,
		lvalue,
		expr
	)
// clang-format on
{
}

LIBRELOG_AST_NODE_ADMIT_VISITOR_FUNCTION(RelogDeclarationAssignment);

LIBRELOG_AST_NODE_GET_TYPE_FUNCTION(RelogDeclarationAssignment);

LIBRELOG_AST_NODE_ADMIT_VISITOR_FUNCTION(RelogSelect);

LIBRELOG_AST_NODE_GET_TYPE_FUNCTION(RelogSelect);

// clang-format off
RelogSelect::RelogSelect(
	std::shared_ptr<IRelogNode> target
) :
	m_target(target)
// clang-format on
{
}

LIBRELOG_AST_NODE_ADMIT_VISITOR_FUNCTION(RelogBitSelect);

LIBRELOG_AST_NODE_GET_TYPE_FUNCTION(RelogBitSelect);

// clang-format off
RelogBitSelect::RelogBitSelect(
	std::shared_ptr<IRelogNode> target,
	std::shared_ptr<IRelogNode> expr
) :
	RelogSelect(
		target
	),
	m_expr(expr)
// clang-format on
{
}

LIBRELOG_AST_NODE_ADMIT_VISITOR_FUNCTION(RelogPartSelect);

LIBRELOG_AST_NODE_GET_TYPE_FUNCTION(RelogPartSelect);

// clang-format off
RelogPartSelect::RelogPartSelect(
	std::shared_ptr<IRelogNode> target,
	PartSelectType type,
	std::pair<std::shared_ptr<IRelogNode>, std::shared_ptr<IRelogNode>> range
) :
	RelogSelect(
		target
	),
	m_type(type),
	m_range(range)
// clang-format on
{
}

LIBRELOG_AST_NODE_ADMIT_VISITOR_FUNCTION(RelogConcatenation);

LIBRELOG_AST_NODE_GET_TYPE_FUNCTION(RelogConcatenation);

// clang-format off
RelogConcatenation::RelogConcatenation(
	std::vector<std::shared_ptr<IRelogNode>> targets
) :
	m_targets(targets)
// clang-format on
{
}

LIBRELOG_AST_NODE_ADMIT_VISITOR_FUNCTION(RelogReplication);

LIBRELOG_AST_NODE_GET_TYPE_FUNCTION(RelogReplication);

// clang-format off
RelogReplication::RelogReplication(
	std::shared_ptr<IRelogNode> replication_expr,
	std::vector<std::shared_ptr<IRelogNode>> targets
) :
	RelogConcatenation(targets),
	m_replication_expr(replication_expr)
// clang-format on
{
}

LIBRELOG_AST_NODE_ADMIT_VISITOR_FUNCTION(RelogModifiedValue);

LIBRELOG_AST_NODE_GET_TYPE_FUNCTION(RelogModifiedValue);

// clang-format off
RelogModifiedValue::RelogModifiedValue(
	std::shared_ptr<IRelogNode> modifier,
	std::shared_ptr<IRelogNode> value
) :
	m_modifier(modifier),
	m_value(value)
// clang-format on
{
}

LIBRELOG_AST_NODE_ADMIT_VISITOR_FUNCTION(RelogValueModifier);

LIBRELOG_AST_NODE_GET_TYPE_FUNCTION(RelogValueModifier);

LIBRELOG_AST_NODE_ADMIT_VISITOR_FUNCTION(RelogValueModifierDelay);

LIBRELOG_AST_NODE_GET_TYPE_FUNCTION(RelogValueModifierDelay);

// clang-format off
RelogValueModifierDelay::RelogValueModifierDelay(
	std::shared_ptr<IRelogNode> delay
) :
	m_delay(delay)
// clang-format on
{
}

LIBRELOG_AST_NODE_ADMIT_VISITOR_FUNCTION(RelogValueModifierRepeated);

LIBRELOG_AST_NODE_GET_TYPE_FUNCTION(RelogValueModifierRepeated);

// clang-format off
RelogValueModifierRepeated::RelogValueModifierRepeated(
	std::shared_ptr<IRelogNode> repeat_expr,
	std::shared_ptr<IRelogNode> modifier
) :
	m_repeat_expr(repeat_expr),
	m_modifier(modifier)
// clang-format on
{
}

LIBRELOG_AST_NODE_ADMIT_VISITOR_FUNCTION(RelogValueModifierAtEventSpecifierList);

LIBRELOG_AST_NODE_GET_TYPE_FUNCTION(RelogValueModifierAtEventSpecifierList);

// clang-format off
RelogValueModifierAtEventSpecifierList::RelogValueModifierAtEventSpecifierList(
	std::vector<std::shared_ptr<IRelogNode>> events
) :
	m_events(events)
// clang-format on
{
}

LIBRELOG_AST_NODE_ADMIT_VISITOR_FUNCTION(RelogUnaryOperator);

LIBRELOG_AST_NODE_GET_TYPE_FUNCTION(RelogUnaryOperator);

// clang-format off
RelogUnaryOperator::RelogUnaryOperator(
	OperatorType op_type,
	std::shared_ptr<IRelogNode> operand
) :
	m_op_type(op_type),
	m_operand(operand)
// clang-format on
{
}

LIBRELOG_AST_NODE_ADMIT_VISITOR_FUNCTION(RelogBinaryOperator);

LIBRELOG_AST_NODE_GET_TYPE_FUNCTION(RelogBinaryOperator);

// clang-format off
RelogBinaryOperator::RelogBinaryOperator(
	OperatorType op_type,
	std::shared_ptr<IRelogNode> operand1,
	std::shared_ptr<IRelogNode> operand2
) :
	m_op_type(op_type),
	m_operand1(operand1),
	m_operand2(operand2)
// clang-format on
{
}

LIBRELOG_AST_NODE_ADMIT_VISITOR_FUNCTION(RelogTernaryConditional);

LIBRELOG_AST_NODE_GET_TYPE_FUNCTION(RelogTernaryConditional);

// clang-format off
RelogTernaryConditional::RelogTernaryConditional(
	std::shared_ptr<IRelogNode> condition,
	std::shared_ptr<IRelogNode> if_expr,
	std::shared_ptr<IRelogNode> else_expr
) :
	m_condition(condition),
	m_if_expr(if_expr),
	m_else_expr(else_expr)
// clang-format on
{
}

LIBRELOG_AST_NODE_ADMIT_VISITOR_FUNCTION(RelogIdentifier);

LIBRELOG_AST_NODE_GET_TYPE_FUNCTION(RelogIdentifier);

// clang-format off
RelogIdentifier::RelogIdentifier(
	std::string identifier
) :
	m_identifier(identifier)
// clang-format on
{
}

LIBRELOG_AST_NODE_ADMIT_VISITOR_FUNCTION(RelogNumberUnsigned);

LIBRELOG_AST_NODE_GET_TYPE_FUNCTION(RelogNumberUnsigned);

// clang-format off
RelogNumberUnsigned::RelogNumberUnsigned(
	unsigned int number
) :
	m_number(number)
// clang-format on
{
}

LIBRELOG_AST_NODE_ADMIT_VISITOR_FUNCTION(RelogNumberBased);

LIBRELOG_AST_NODE_GET_TYPE_FUNCTION(RelogNumberBased);

// clang-format off
RelogNumberBased::RelogNumberBased(
	unsigned int bit_count,
	char base,
	std::string number
) :
	m_bit_count(bit_count),
	m_base(base),
	m_number(number)
// clang-format on
{
}

LIBRELOG_AST_NODE_ADMIT_VISITOR_FUNCTION(RelogNumberReal);

LIBRELOG_AST_NODE_GET_TYPE_FUNCTION(RelogNumberReal);

// clang-format off
RelogNumberReal::RelogNumberReal(
	double number
) :
	m_number(number)
// clang-format on
{
}

LIBRELOG_AST_NODE_ADMIT_VISITOR_FUNCTION(RelogString);

LIBRELOG_AST_NODE_GET_TYPE_FUNCTION(RelogString);

// clang-format off
RelogString::RelogString(
	std::string string
) :
	m_string(string)
// clang-format on
{
}

} // namespace librelog::ast
