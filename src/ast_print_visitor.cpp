#include "librelog/ast_print_visitor.hpp"

namespace librelog::ast
{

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

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wunused-parameter"
void
RelogPrintNodeVisitor::visit(RelogType& node)
{
	printTabs();
	m_o << "RelogType" << '\n';
}
#pragma GCC diagnostic pop

void
RelogPrintNodeVisitor::visit(RelogLogicType& node)
{
	printTabs();
	m_o << "RelogLogicType" << '\n';

	pushTab();

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wswitch-default"
	switch(node.m_type)
	{
		case RelogLogicType::LogicType::WIRE:
			printTabs();
			m_o << "WIRE" << '\n';
			break;
		case RelogLogicType::LogicType::WAND:
			printTabs();
			m_o << "WAND" << '\n';
			break;
		case RelogLogicType::LogicType::WOR:
			printTabs();
			m_o << "WOR" << '\n';
			break;
		case RelogLogicType::LogicType::TRI:
			printTabs();
			m_o << "TRI" << '\n';
			break;
		case RelogLogicType::LogicType::TRIAND:
			printTabs();
			m_o << "TRIAND" << '\n';
			break;
		case RelogLogicType::LogicType::TRIOR:
			printTabs();
			m_o << "TRIOR" << '\n';
			break;
		case RelogLogicType::LogicType::TRI0:
			printTabs();
			m_o << "TRI0" << '\n';
			break;
		case RelogLogicType::LogicType::TRI1:
			printTabs();
			m_o << "TRI1" << '\n';
			break;
		case RelogLogicType::LogicType::SUPPLY0:
			printTabs();
			m_o << "SUPPLY0" << '\n';
			break;
		case RelogLogicType::LogicType::SUPPLY1:
			printTabs();
			m_o << "SUPPLY1" << '\n';
			break;
		case RelogLogicType::LogicType::REG:
			printTabs();
			m_o << "REG" << '\n';
			break;
	}
#pragma GCC diagnostic pop

	popTab();
}

void
RelogPrintNodeVisitor::visit(RelogNamedType& node)
{
	printTabs();
	m_o << "RelogNamedType" << '\n';

	pushTab();

	printTabs();
	m_o << node.m_type_name << '\n';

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

} // namespace librelog::ast
