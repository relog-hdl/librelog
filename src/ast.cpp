#include "librelog/ast.hxx"

#include <cassert>

namespace librelog::ast
{

std::shared_ptr<IRelogNode> shared_nullptr = nullptr;

// clang-format off
RelogPrintVisitor::RelogPrintVisitor(
	std::ostream& o_
) :
o(o_)
// clang-format on
{
}

inline void
RelogPrintVisitor::pushTab()
{
	tabs.push_back('\t');
}

inline void
RelogPrintVisitor::popTab()
{
	tabs.pop_back();
}

inline void
RelogPrintVisitor::printTabs()
{
	o << tabs;
}

void
RelogPrintVisitor::visit(RelogModuleDeclaration& node)
{
	printTabs();
	o << "RelogModuleDeclaration" << '\n';

	pushTab();

	node.identifier->admit(*this);
	for(auto&& parameter : node.parameters)
		parameter->admit(*this);
	for(auto&& connection : node.connections)
		connection->admit(*this);

	popTab();
}

void
RelogPrintVisitor::visit(RelogModuleDefinition& node)
{
	printTabs();
	o << "RelogModuleDefinition" << '\n';

	pushTab();

	node.identifier->admit(*this);
	for(auto&& parameter : node.parameters)
		parameter->admit(*this);
	for(auto&& connection : node.connections)
		connection->admit(*this);
	node.body->admit(*this);

	popTab();
}

void
RelogPrintVisitor::visit(RelogModuleParameterDeclaration& node)
{
	printTabs();
	o << "RelogModuleParameterDeclaration" << '\n';

	pushTab();

	node.identifier->admit(*this);
	node.default_expr->admit(*this);

	popTab();
}

void
RelogPrintVisitor::visit(RelogModuleConnectionDeclaration& node)
{
	printTabs();
	o << "RelogModuleConnectionDeclaration" << '\n';

	pushTab();

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wswitch-default"
	switch(node.direction)
	{
		case RelogModuleConnectionDeclaration::ConnectionDirection::INPUT:
			printTabs();
			o << "INPUT" << '\n';
			break;
		case RelogModuleConnectionDeclaration::ConnectionDirection::OUTPUT:
			printTabs();
			o << "OUTPUT" << '\n';
			break;
		case RelogModuleConnectionDeclaration::ConnectionDirection::INOUT:
			printTabs();
			o << "INOUT" << '\n';
			break;
	}
#pragma GCC diagnostic pop
	node.type->admit(*this);
	if(node.range.has_value())
	{
		node.range.value().first->admit(*this);
		node.range.value().second->admit(*this);
	}
	node.identifier->admit(*this);

	popTab();
}

void
RelogPrintVisitor::visit(RelogStatementList& node)
{
	printTabs();
	o << "RelogStatementList" << '\n';

	pushTab();

	for(auto&& statement : node.statements)
		statement->admit(*this);

	popTab();
}

void
RelogPrintVisitor::visit(RelogTopLevelStatementList& node)
{
	printTabs();
	o << "RelogTopLevelStatementList" << '\n';

	pushTab();

	for(auto&& statement : node.statements)
		statement->admit(*this);

	popTab();
}

void
RelogPrintVisitor::visit(RelogIfConditional& node)
{
	printTabs();
	o << "RelogIfConditional" << '\n';

	pushTab();

	node.condition->admit(*this);
	node.if_body->admit(*this);
	node.else_body->admit(*this);

	popTab();
}

void
RelogPrintVisitor::visit(RelogSwitchConditional& node)
{
	printTabs();
	o << "RelogSwitchConditional" << '\n';

	pushTab();

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wswitch-default"
	switch(node.switch_type)
	{
		case RelogSwitchConditional::SwitchType::SWITCH:
			printTabs();
			o << "SWITCH" << '\n';
			break;
		case RelogSwitchConditional::SwitchType::ZSWITCH:
			printTabs();
			o << "ZSWITCH" << '\n';
			break;
		case RelogSwitchConditional::SwitchType::XSWITCH:
			printTabs();
			o << "XSWITCH" << '\n';
			break;
	}
#pragma GCC diagnostic pop
	node.switch_expr->admit(*this);
	for(auto&& case_st : node.cases)
		case_st->admit(*this);

	popTab();
}

void
RelogPrintVisitor::visit(RelogSwitchCase& node)
{
	printTabs();
	o << "RelogSwitchCase" << '\n';

	pushTab();

	for(auto&& condition : node.conditions)
		condition->admit(*this);
	node.body->admit(*this);

	popTab();
}

void
RelogPrintVisitor::visit(RelogWhileLoop& node)
{
	printTabs();
	o << "RelogWhileLoop" << '\n';

	pushTab();

	printTabs();
	o << "is_do_while: " << (node.is_do_while ? "TRUE" : "FALSE") << '\n';
	node.condition->admit(*this);
	node.body->admit(*this);

	popTab();
}

void
RelogPrintVisitor::visit(RelogForLoop& node)
{
	printTabs();
	o << "RelogForLoop" << '\n';

	pushTab();

	node.intial_assingment->admit(*this);
	node.condition->admit(*this);
	node.repeating_assignment->admit(*this);
	node.body->admit(*this);

	popTab();
}

void
RelogPrintVisitor::visit(RelogAtEvent& node)
{
	printTabs();
	o << "RelogAtEvent" << '\n';

	pushTab();

	for(auto&& event : node.events)
		event->admit(*this);

	popTab();
}

void
RelogPrintVisitor::visit(RelogAtEvery& node)
{
	printTabs();
	o << "RelogAtEvery" << '\n';

	pushTab();

	for(auto&& event : node.events)
		event->admit(*this);
	node.body->admit(*this);

	popTab();
}

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wunused-parameter"
void
RelogPrintVisitor::visit(RelogAtEventSpecifier& node)
{
	printTabs();
	o << "RelogAtEventSpecifier" << '\n';
}
#pragma GCC diagnostic pop

void
RelogPrintVisitor::visit(RelogAtEventSpecifierSignal& node)
{
	printTabs();
	o << "RelogAtEventSpecifierSignal" << '\n';

	pushTab();

	node.signal->admit(*this);

	popTab();
}

void
RelogPrintVisitor::visit(RelogAtEventSpecifierSignalEdge& node)
{
	printTabs();
	o << "RelogAtEventSpecifierSignalEdge" << '\n';

	pushTab();

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wswitch-default"
	switch(node.edge_type)
	{
		case RelogAtEventSpecifierSignalEdge::EdgeType::RISE:
			printTabs();
			o << "RISE" << '\n';
			break;
		case RelogAtEventSpecifierSignalEdge::EdgeType::FALL:
			printTabs();
			o << "FALL" << '\n';
			break;
		case RelogAtEventSpecifierSignalEdge::EdgeType::EDGE_01:
			printTabs();
			o << "EDGE_01" << '\n';
			break;
		case RelogAtEventSpecifierSignalEdge::EdgeType::EDGE_10:
			printTabs();
			o << "EDGE_10" << '\n';
			break;
		case RelogAtEventSpecifierSignalEdge::EdgeType::EDGE_0x:
			printTabs();
			o << "EDGE_0x" << '\n';
			break;
		case RelogAtEventSpecifierSignalEdge::EdgeType::EDGE_1x:
			printTabs();
			o << "EDGE_1x" << '\n';
			break;
		case RelogAtEventSpecifierSignalEdge::EdgeType::EDGE_x1:
			printTabs();
			o << "EDGE_x1" << '\n';
			break;
		case RelogAtEventSpecifierSignalEdge::EdgeType::EDGE_x0:
			printTabs();
			o << "EDGE_x0" << '\n';
			break;
		case RelogAtEventSpecifierSignalEdge::EdgeType::EDGE_UNK:
			printTabs();
			o << "EDGE_UNK" << '\n';
			break;
	}
#pragma GCC diagnostic pop
	node.signal->admit(*this);

	popTab();
}

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wunused-parameter"
void
RelogPrintVisitor::visit(RelogAtEventSpecifierInit& node)
{
	printTabs();
	o << "RelogAtEventSpecifierInit" << '\n';
}
#pragma GCC diagnostic pop

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wunused-parameter"
void
RelogPrintVisitor::visit(RelogAtEventSpecifierAuto& node)
{
	printTabs();
	o << "RelogAtEventSpecifierAuto" << '\n';
}
#pragma GCC diagnostic pop

void
RelogPrintVisitor::visit(RelogRepeat& node)
{
	printTabs();
	o << "RelogRepeat" << '\n';

	pushTab();

	node.repeat_expr->admit(*this);
	node.body->admit(*this);

	popTab();
}

void
RelogPrintVisitor::visit(RelogGenerate& node)
{
	printTabs();
	o << "RelogGenerate" << '\n';

	pushTab();

	node.genvar->admit(*this);
	node.body->admit(*this);

	popTab();
}

void
RelogPrintVisitor::visit(RelogModuleInstantiation& node)
{
	printTabs();
	o << "RelogModuleInstantiation" << '\n';

	pushTab();

	node.module_identifier->admit(*this);
	node.instance_identifier->admit(*this);
	for(auto&& parameter : node.parameters)
		parameter->admit(*this);
	for(auto&& connection : node.connections)
		connection->admit(*this);

	popTab();
}

void
RelogPrintVisitor::visit(RelogModuleParameterNamed& node)
{
	printTabs();
	o << "RelogModuleParameterNamed" << '\n';

	pushTab();

	node.identifier->admit(*this);
	node.expr->admit(*this);

	popTab();
}

void
RelogPrintVisitor::visit(RelogModuleConnectionNamed& node)
{
	printTabs();
	o << "RelogModuleConnectionNamed" << '\n';

	pushTab();

	node.identifier->admit(*this);
	node.expr->admit(*this);

	popTab();
}

void
RelogPrintVisitor::visit(RelogDelayStatement& node)
{
	printTabs();
	o << "RelogDelayStatement" << '\n';

	pushTab();

	node.delay->admit(*this);
	if(node.body.has_value())
		node.body.value()->admit(*this);

	popTab();
}

void
RelogPrintVisitor::visit(RelogDeclarationList& node)
{
	printTabs();
	o << "RelogDeclarationList" << '\n';

	pushTab();

	node.type->admit(*this);
	if(node.range.has_value())
	{
		node.range.value().first->admit(*this);
		node.range.value().second->admit(*this);
	}
	for(auto&& declaration : node.declarations)
		declaration->admit(*this);

	popTab();
}

void
RelogPrintVisitor::visit(RelogAssignment& node)
{
	printTabs();
	o << "RelogAssignment" << '\n';

	pushTab();

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wswitch-default"
	switch(node.assignment_type)
	{
		case RelogAssignment::AssignmentType::CONTINOUS:
			printTabs();
			o << "CONTINOUS" << '\n';
			break;
		case RelogAssignment::AssignmentType::BLOCKING:
			printTabs();
			o << "BLOCKING" << '\n';
			break;
		case RelogAssignment::AssignmentType::NON_BLOCKING:
			printTabs();
			o << "NON_BLOCKING" << '\n';
			break;
	}
#pragma GCC diagnostic pop
	node.lvalue->admit(*this);
	node.expr->admit(*this);

	popTab();
}

void
RelogPrintVisitor::visit(RelogLoopAssignment& node)
{
	printTabs();
	o << "RelogLoopAssignment" << '\n';

	pushTab();

	node.lvalue->admit(*this);
	node.expr->admit(*this);

	popTab();
}

void
RelogPrintVisitor::visit(RelogDeclarationAssignment& node)
{
	printTabs();
	o << "RelogDeclarationAssignment" << '\n';

	pushTab();

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wswitch-default"
	switch(node.assignment_type)
	{
		case RelogAssignment::AssignmentType::CONTINOUS:
			printTabs();
			o << "CONTINOUS" << '\n';
			break;
		case RelogAssignment::AssignmentType::BLOCKING:
			printTabs();
			o << "BLOCKING" << '\n';
			break;
		case RelogAssignment::AssignmentType::NON_BLOCKING:
			printTabs();
			o << "NON_BLOCKING" << '\n';
			break;
	}
#pragma GCC diagnostic pop
	node.lvalue->admit(*this);
	node.expr->admit(*this);

	popTab();
}

void
RelogPrintVisitor::visit(RelogModifiedValue& node)
{
	printTabs();
	o << "RelogModifiedValue" << '\n';

	pushTab();

	node.modifier->admit(*this);
	node.value->admit(*this);

	popTab();
}

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wunused-parameter"
void
RelogPrintVisitor::visit(RelogValueModifier& node)
{
	printTabs();
	o << "RelogValueModifier" << '\n';
}
#pragma GCC diagnostic pop

void
RelogPrintVisitor::visit(RelogValueModifierDelay& node)
{
	printTabs();
	o << "RelogValueModifierDelay" << '\n';

	pushTab();

	node.delay->admit(*this);

	popTab();
}

void
RelogPrintVisitor::visit(RelogValueModifierRepeated& node)
{
	printTabs();
	o << "RelogValueModifierRepeated" << '\n';

	pushTab();

	node.repeat_expr->admit(*this);
	node.modifier->admit(*this);

	popTab();
}

void
RelogPrintVisitor::visit(RelogValueModifierAtEventSpecifierList& node)
{
	printTabs();
	o << "RelogValueModifierAtEventSpecifierList" << '\n';

	pushTab();

	for(auto&& event : node.events)
		event->admit(*this);

	popTab();
}

void
RelogPrintVisitor::visit(RelogUnaryOperator& node)
{
	printTabs();
	o << "RelogUnaryOperator" << '\n';

	pushTab();

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wswitch-default"
	switch(node.op_type)
	{
		case RelogUnaryOperator::OperatorType::PLUS:
			printTabs();
			o << "PLUS" << '\n';
			break;
		case RelogUnaryOperator::OperatorType::MINUS:
			printTabs();
			o << "MINUS" << '\n';
			break;
		case RelogUnaryOperator::OperatorType::LOGICAL_NEGATION:
			printTabs();
			o << "LOGICAL_NEGATION" << '\n';
			break;
		case RelogUnaryOperator::OperatorType::BITWISE_NEGATION:
			printTabs();
			o << "BITWISE_NEGATION" << '\n';
			break;
		case RelogUnaryOperator::OperatorType::REDUCTION_AND:
			printTabs();
			o << "REDUCTION_AND" << '\n';
			break;
		case RelogUnaryOperator::OperatorType::REDUCTION_NAND:
			printTabs();
			o << "REDUCTION_NAND" << '\n';
			break;
		case RelogUnaryOperator::OperatorType::REDUCTION_OR:
			printTabs();
			o << "REDUCTION_OR" << '\n';
			break;
		case RelogUnaryOperator::OperatorType::REDUCTION_NOR:
			printTabs();
			o << "REDUCTION_NOR" << '\n';
			break;
		case RelogUnaryOperator::OperatorType::REDUCTION_XOR:
			printTabs();
			o << "REDUCTION_XOR" << '\n';
			break;
		case RelogUnaryOperator::OperatorType::REDUCTION_XNOR:
			printTabs();
			o << "REDUCTION_XNOR" << '\n';
			break;
	}
#pragma GCC diagnostic pop
	node.operand->admit(*this);

	popTab();
}

void
RelogPrintVisitor::visit(RelogBinaryOperator& node)
{
	printTabs();
	o << "RelogBinaryOperator" << '\n';

	pushTab();

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wswitch-default"
	switch(node.op_type)
	{
		case RelogBinaryOperator::OperatorType::PLUS:
			printTabs();
			o << "PLUS" << '\n';
			break;
		case RelogBinaryOperator::OperatorType::MINUS:
			printTabs();
			o << "MINUS" << '\n';
			break;
		case RelogBinaryOperator::OperatorType::MULTIPLY:
			printTabs();
			o << "MULTIPLY" << '\n';
			break;
		case RelogBinaryOperator::OperatorType::DIVIDE:
			printTabs();
			o << "DIVIDE" << '\n';
			break;
		case RelogBinaryOperator::OperatorType::MODULUS:
			printTabs();
			o << "MODULUS" << '\n';
			break;
		case RelogBinaryOperator::OperatorType::EQUALS:
			printTabs();
			o << "EQUALS" << '\n';
			break;
		case RelogBinaryOperator::OperatorType::NOT_EQUALS:
			printTabs();
			o << "NOT_EQUALS" << '\n';
			break;
		case RelogBinaryOperator::OperatorType::LOGICAL_AND:
			printTabs();
			o << "LOGICAL_AND" << '\n';
			break;
		case RelogBinaryOperator::OperatorType::LOGICAL_OR:
			printTabs();
			o << "LOGICAL_OR" << '\n';
			break;
		case RelogBinaryOperator::OperatorType::LESS_THAN:
			printTabs();
			o << "LESS_THAN" << '\n';
			break;
		case RelogBinaryOperator::OperatorType::LESS_THAN_OR_EQ:
			printTabs();
			o << "LESS_THAN_OR_EQ" << '\n';
			break;
		case RelogBinaryOperator::OperatorType::GREATER_THAN:
			printTabs();
			o << "GREATER_THAN" << '\n';
			break;
		case RelogBinaryOperator::OperatorType::GREATER_THAN_OR_EQ:
			printTabs();
			o << "GREATER_THAN_OR_EQ" << '\n';
			break;
		case RelogBinaryOperator::OperatorType::BITWISE_AND:
			printTabs();
			o << "BITWISE_AND" << '\n';
			break;
		case RelogBinaryOperator::OperatorType::BITWISE_OR:
			printTabs();
			o << "BITWISE_OR" << '\n';
			break;
		case RelogBinaryOperator::OperatorType::BITWISE_XOR:
			printTabs();
			o << "BITWISE_XOR" << '\n';
			break;
		case RelogBinaryOperator::OperatorType::BITWISE_XNOR:
			printTabs();
			o << "BITWISE_XNOR" << '\n';
			break;
		case RelogBinaryOperator::OperatorType::LOGICAL_SHIFT_RIGHT:
			printTabs();
			o << "LOGICAL_SHIFT_RIGHT" << '\n';
			break;
		case RelogBinaryOperator::OperatorType::LOGICAL_SHIFT_LEFT:
			printTabs();
			o << "LOGICAL_SHIFT_LEFT" << '\n';
			break;
		case RelogBinaryOperator::OperatorType::ARITHMETIC_SHIFT_RIGHT:
			printTabs();
			o << "ARITHMETIC_SHIFT_RIGHT" << '\n';
			break;
		case RelogBinaryOperator::OperatorType::ARITHMETIC_SHIFT_LEFT:
			printTabs();
			o << "ARITHMETIC_SHIFT_LEFT" << '\n';
			break;
	}
#pragma GCC diagnostic pop
	node.operand1->admit(*this);
	node.operand2->admit(*this);

	popTab();
}

void
RelogPrintVisitor::visit(RelogTernaryConditional& node)
{
	printTabs();
	o << "RelogTernaryConditional" << '\n';

	pushTab();

	node.condition->admit(*this);
	node.if_expr->admit(*this);
	node.else_expr->admit(*this);

	popTab();
}

void
RelogPrintVisitor::visit(RelogIdentifier& node)
{
	printTabs();
	o << "RelogIdentifier" << '\n';

	pushTab();

	printTabs();
	o << node.identifier << '\n';

	popTab();
}

void
RelogPrintVisitor::visit(RelogNumberUnsigned& node)
{
	printTabs();
	o << "RelogNumberUnsigned" << '\n';

	pushTab();

	printTabs();
	o << node.number << '\n';

	popTab();
}

void
RelogPrintVisitor::visit(RelogNumberBased& node)
{
	printTabs();
	o << "RelogNumberBased" << '\n';

	pushTab();

	printTabs();
	o << node.bit_count << '\'' << node.base << node.number << '\n';

	popTab();
}

void
RelogPrintVisitor::visit(RelogNumberReal& node)
{
	printTabs();
	o << "RelogNumberReal" << '\n';

	pushTab();

	printTabs();
	o << node.number << '\n';

	popTab();
}

void
RelogPrintVisitor::visit(RelogString& node)
{
	printTabs();
	o << "RelogString" << '\n';

	pushTab();

	printTabs();
	o << node.string << '\n';

	popTab();
}

// clang-format off
RelogLinkVisitor::RelogLinkVisitor(
	std::shared_ptr<IRelogNode> root_
) :
	root(root_)
// clang-format on
{
	link_stack.push_front(root);
}

void
RelogLinkVisitor::linkRoot(IRelogNode& node)
{
	assert(link_stack.size() == 1);

	node.parent_ptr = shared_nullptr;
	node.self_ptr = root;
}

void
RelogLinkVisitor::link(IRelogNode& node)
{
	assert(link_stack.size() >= 2);

	node.parent_ptr = link_stack.at(1);
	node.self_ptr = link_stack.at(0);
}

void
RelogLinkVisitor::pushStackAndVsit(std::shared_ptr<IRelogNode>& node)
{
	link_stack.push_front(std::shared_ptr{node});
	node->admit(*this);
}

inline void
RelogLinkVisitor::popStack()
{
	link_stack.pop_front();
}

void
RelogLinkVisitor::visit(RelogModuleDeclaration& node)
{
	link(node);

	pushStackAndVsit(node.identifier);
	for(auto&& parameter : node.parameters)
		pushStackAndVsit(parameter);
	for(auto&& connection : node.connections)
		pushStackAndVsit(connection);

	popStack();
}

void
RelogLinkVisitor::visit(RelogModuleDefinition& node)
{
	link(node);

	pushStackAndVsit(node.identifier);
	for(auto&& parameter : node.parameters)
		pushStackAndVsit(parameter);
	for(auto&& connection : node.connections)
		pushStackAndVsit(connection);
	pushStackAndVsit(node.body);

	popStack();
}

void
RelogLinkVisitor::visit(RelogModuleParameterDeclaration& node)
{
	link(node);

	pushStackAndVsit(node.identifier);
	pushStackAndVsit(node.default_expr);

	popStack();
}

void
RelogLinkVisitor::visit(RelogModuleConnectionDeclaration& node)
{
	link(node);

	pushStackAndVsit(node.type);
	if(node.range.has_value())
	{
		pushStackAndVsit(node.range.value().first);
		pushStackAndVsit(node.range.value().second);
	}
	pushStackAndVsit(node.identifier);

	popStack();
}

void
RelogLinkVisitor::visit(RelogStatementList& node)
{
	link(node);

	for(auto&& statement : node.statements)
		pushStackAndVsit(statement);

	popStack();
}

void
RelogLinkVisitor::visit(RelogTopLevelStatementList& node)
{
	linkRoot(node);

	for(auto&& statement : node.statements)
		pushStackAndVsit(statement);
}

void
RelogLinkVisitor::visit(RelogIfConditional& node)
{
	link(node);

	pushStackAndVsit(node.condition);
	pushStackAndVsit(node.if_body);
	pushStackAndVsit(node.else_body);

	popStack();
}

void
RelogLinkVisitor::visit(RelogSwitchConditional& node)
{
	link(node);

	pushStackAndVsit(node.switch_expr);
	for(auto&& case_stmt : node.cases)
		pushStackAndVsit(case_stmt);

	popStack();
}

void
RelogLinkVisitor::visit(RelogSwitchCase& node)
{
	link(node);

	for(auto&& condition : node.conditions)
		pushStackAndVsit(condition);
	pushStackAndVsit(node.body);

	popStack();
}

void
RelogLinkVisitor::visit(RelogWhileLoop& node)
{
	link(node);

	pushStackAndVsit(node.condition);
	pushStackAndVsit(node.body);

	popStack();
}

void
RelogLinkVisitor::visit(RelogForLoop& node)
{
	link(node);

	pushStackAndVsit(node.intial_assingment);
	pushStackAndVsit(node.condition);
	pushStackAndVsit(node.repeating_assignment);
	pushStackAndVsit(node.body);

	popStack();
}

void
RelogLinkVisitor::visit(RelogAtEvent& node)
{
	link(node);

	for(auto&& event : node.events)
		pushStackAndVsit(event);

	popStack();
}

void
RelogLinkVisitor::visit(RelogAtEvery& node)
{
	link(node);

	for(auto&& event : node.events)
		pushStackAndVsit(event);
	pushStackAndVsit(node.body);

	popStack();
}

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wsuggest-attribute=noreturn"
void
RelogLinkVisitor::visit(RelogAtEventSpecifier& node)
{
	std::abort(); // Nodes of this type will not be instanced

	link(node);

	popStack();
}
#pragma GCC diagnostic pop

void
RelogLinkVisitor::visit(RelogAtEventSpecifierSignal& node)
{
	link(node);

	pushStackAndVsit(node.signal);

	popStack();
}

void
RelogLinkVisitor::visit(RelogAtEventSpecifierSignalEdge& node)
{
	link(node);

	pushStackAndVsit(node.signal);

	popStack();
}

void
RelogLinkVisitor::visit(RelogAtEventSpecifierInit& node)
{
	link(node);

	popStack();
}

void
RelogLinkVisitor::visit(RelogAtEventSpecifierAuto& node)
{
	link(node);

	popStack();
}

void
RelogLinkVisitor::visit(RelogRepeat& node)
{
	link(node);

	pushStackAndVsit(node.repeat_expr);
	pushStackAndVsit(node.body);

	popStack();
}

void
RelogLinkVisitor::visit(RelogGenerate& node)
{
	link(node);

	pushStackAndVsit(node.genvar);
	pushStackAndVsit(node.body);

	popStack();
}

void
RelogLinkVisitor::visit(RelogModuleInstantiation& node)
{
	link(node);

	pushStackAndVsit(node.module_identifier);
	pushStackAndVsit(node.instance_identifier);
	for(auto&& parameter : node.parameters)
		pushStackAndVsit(parameter);
	for(auto&& connection : node.connections)
		pushStackAndVsit(connection);

	popStack();
}

void
RelogLinkVisitor::visit(RelogModuleParameterNamed& node)
{
	link(node);

	pushStackAndVsit(node.identifier);
	pushStackAndVsit(node.expr);

	popStack();
}

void
RelogLinkVisitor::visit(RelogModuleConnectionNamed& node)
{
	link(node);

	pushStackAndVsit(node.identifier);
	pushStackAndVsit(node.expr);

	popStack();
}

void
RelogLinkVisitor::visit(RelogDelayStatement& node)
{
	link(node);

	pushStackAndVsit(node.delay);
	if(node.body.has_value())
		pushStackAndVsit(node.body.value());

	popStack();
}

void
RelogLinkVisitor::visit(RelogDeclarationList& node)
{
	link(node);

	pushStackAndVsit(node.type);
	if(node.range.has_value())
	{
		pushStackAndVsit(node.range.value().first);
		pushStackAndVsit(node.range.value().second);
	}
	for(auto&& declaration : node.declarations)
		pushStackAndVsit(declaration);

	popStack();
}

void
RelogLinkVisitor::visit(RelogAssignment& node)
{
	link(node);

	pushStackAndVsit(node.lvalue);
	pushStackAndVsit(node.expr);

	popStack();
}

void
RelogLinkVisitor::visit(RelogLoopAssignment& node)
{
	link(node);

	pushStackAndVsit(node.lvalue);
	pushStackAndVsit(node.expr);

	popStack();
}

void
RelogLinkVisitor::visit(RelogDeclarationAssignment& node)
{
	link(node);

	pushStackAndVsit(node.lvalue);
	pushStackAndVsit(node.expr);

	popStack();
}

void
RelogLinkVisitor::visit(RelogModifiedValue& node)
{
	link(node);

	pushStackAndVsit(node.modifier);
	pushStackAndVsit(node.value);

	popStack();
}

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wsuggest-attribute=noreturn"
void
RelogLinkVisitor::visit(RelogValueModifier& node)
{
	std::abort(); // Nodes of this type will not be instanced

	link(node);

	popStack();
}
#pragma GCC diagnostic pop

void
RelogLinkVisitor::visit(RelogValueModifierDelay& node)
{
	link(node);

	pushStackAndVsit(node.delay);

	popStack();
}

void
RelogLinkVisitor::visit(RelogValueModifierRepeated& node)
{
	link(node);

	pushStackAndVsit(node.repeat_expr);
	pushStackAndVsit(node.modifier);

	popStack();
}

void
RelogLinkVisitor::visit(RelogValueModifierAtEventSpecifierList& node)
{
	link(node);

	for(auto&& event : node.events)
		pushStackAndVsit(event);

	popStack();
}

void
RelogLinkVisitor::visit(RelogUnaryOperator& node)
{
	link(node);

	pushStackAndVsit(node.operand);

	popStack();
}

void
RelogLinkVisitor::visit(RelogBinaryOperator& node)
{
	link(node);

	pushStackAndVsit(node.operand1);
	pushStackAndVsit(node.operand2);

	popStack();
}

void
RelogLinkVisitor::visit(RelogTernaryConditional& node)
{
	link(node);

	pushStackAndVsit(node.condition);
	pushStackAndVsit(node.if_expr);
	pushStackAndVsit(node.else_expr);

	popStack();
}

void
RelogLinkVisitor::visit(RelogIdentifier& node)
{
	link(node);

	popStack();
}

void
RelogLinkVisitor::visit(RelogNumberUnsigned& node)
{
	link(node);

	popStack();
}

void
RelogLinkVisitor::visit(RelogNumberBased& node)
{
	link(node);

	popStack();
}

void
RelogLinkVisitor::visit(RelogNumberReal& node)
{
	link(node);

	popStack();
}

void
RelogLinkVisitor::visit(RelogString& node)
{
	link(node);

	popStack();
}

LIBRELOG_AST_NODE_GET_TYPE_FUNCTION(IRelogNode);

LIBRELOG_AST_NODE_ADMIT_VISITOR_FUNCTION(RelogModuleDeclaration);

LIBRELOG_AST_NODE_GET_TYPE_FUNCTION(RelogModuleDeclaration);

// clang-format off
RelogModuleDeclaration::RelogModuleDeclaration(
	std::shared_ptr<IRelogNode> identifier_,
	std::vector<std::shared_ptr<IRelogNode>> parameters_,
	std::vector<std::shared_ptr<IRelogNode>> connections_
) :
	identifier(identifier_),
	parameters(parameters_),
	connections(connections_)
// clang-format on
{
}

LIBRELOG_AST_NODE_ADMIT_VISITOR_FUNCTION(RelogModuleDefinition);

LIBRELOG_AST_NODE_GET_TYPE_FUNCTION(RelogModuleDefinition);

// clang-format off
RelogModuleDefinition::RelogModuleDefinition(
	std::shared_ptr<IRelogNode> identifier_,
	std::vector<std::shared_ptr<IRelogNode>> parameters_,
	std::vector<std::shared_ptr<IRelogNode>> connections_,
	std::shared_ptr<IRelogNode> body_
) :
	identifier(identifier_),
	parameters(parameters_),
	connections(connections_),
	body(body_)
// clang-format on
{
}

LIBRELOG_AST_NODE_ADMIT_VISITOR_FUNCTION(RelogModuleParameterDeclaration);

LIBRELOG_AST_NODE_GET_TYPE_FUNCTION(RelogModuleParameterDeclaration);

// clang-format off
RelogModuleParameterDeclaration::RelogModuleParameterDeclaration(
	std::shared_ptr<IRelogNode> identifier_,
	std::shared_ptr<IRelogNode> default_expr_
) :
	identifier(identifier_),
	default_expr(default_expr_)
// clang-format on
{
}

LIBRELOG_AST_NODE_ADMIT_VISITOR_FUNCTION(RelogModuleConnectionDeclaration);

LIBRELOG_AST_NODE_GET_TYPE_FUNCTION(RelogModuleConnectionDeclaration);

// clang-format off
RelogModuleConnectionDeclaration::RelogModuleConnectionDeclaration(
	ConnectionDirection direction_,
	std::shared_ptr<IRelogNode> type_,
	std::optional<std::pair<std::shared_ptr<IRelogNode>, std::shared_ptr<IRelogNode>>> range_,
	std::shared_ptr<IRelogNode> identifier_
) :
	direction(direction_),
	type(type_),
	range(range_),
	identifier(identifier_)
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
	std::shared_ptr<IRelogNode> condition_
) :
	condition(condition_)
// clang-format on
{
}

LIBRELOG_AST_NODE_ADMIT_VISITOR_FUNCTION(RelogSwitchConditional);

LIBRELOG_AST_NODE_GET_TYPE_FUNCTION(RelogSwitchConditional);

// clang-format off
RelogSwitchConditional::RelogSwitchConditional(
	SwitchType switch_type_,
	std::shared_ptr<IRelogNode> switch_expr_
) :
	switch_type(switch_type_),
	switch_expr(switch_expr_)
// clang-format on
{
}

LIBRELOG_AST_NODE_ADMIT_VISITOR_FUNCTION(RelogSwitchCase);

LIBRELOG_AST_NODE_GET_TYPE_FUNCTION(RelogSwitchCase);

// clang-format off
RelogSwitchCase::RelogSwitchCase(
	std::vector<std::shared_ptr<IRelogNode>> conditions_
) :
	conditions(conditions_)
// clang-format on
{
}

RelogSwitchCase::RelogSwitchCase() {}

LIBRELOG_AST_NODE_ADMIT_VISITOR_FUNCTION(RelogWhileLoop);

LIBRELOG_AST_NODE_GET_TYPE_FUNCTION(RelogWhileLoop);

// clang-format off
RelogWhileLoop::RelogWhileLoop(
	std::shared_ptr<IRelogNode> condition_
) :
	condition(condition_)
// clang-format on
{
}

LIBRELOG_AST_NODE_ADMIT_VISITOR_FUNCTION(RelogForLoop);

LIBRELOG_AST_NODE_GET_TYPE_FUNCTION(RelogForLoop);

// clang-format off
RelogForLoop::RelogForLoop(
	std::shared_ptr<IRelogNode> intial_assingment_,
	std::shared_ptr<IRelogNode> condition_,
	std::shared_ptr<IRelogNode> repeating_assignment_
) :
	intial_assingment(intial_assingment_),
	condition(condition_),
	repeating_assignment(repeating_assignment_)
// clang-format on
{
}

LIBRELOG_AST_NODE_ADMIT_VISITOR_FUNCTION(RelogAtEvent);

LIBRELOG_AST_NODE_GET_TYPE_FUNCTION(RelogAtEvent);

// clang-format off
RelogAtEvent::RelogAtEvent(
	std::vector<std::shared_ptr<IRelogNode>> events_
) :
	events(events_)
// clang-format on
{
}

LIBRELOG_AST_NODE_ADMIT_VISITOR_FUNCTION(RelogAtEvery);

LIBRELOG_AST_NODE_GET_TYPE_FUNCTION(RelogAtEvery);

// clang-format off
RelogAtEvery::RelogAtEvery(
	std::vector<std::shared_ptr<IRelogNode>> events_,
	std::shared_ptr<IRelogNode> body_
) :
	events(events_),
	body(body_)
// clang-format on
{
}

LIBRELOG_AST_NODE_ADMIT_VISITOR_FUNCTION(RelogAtEventSpecifier);

LIBRELOG_AST_NODE_GET_TYPE_FUNCTION(RelogAtEventSpecifier);

LIBRELOG_AST_NODE_ADMIT_VISITOR_FUNCTION(RelogAtEventSpecifierSignal);

LIBRELOG_AST_NODE_GET_TYPE_FUNCTION(RelogAtEventSpecifierSignal);

// clang-format off
RelogAtEventSpecifierSignal::RelogAtEventSpecifierSignal(
	std::shared_ptr<IRelogNode> signal_
) :
	signal(signal_)
// clang-format on
{
}

LIBRELOG_AST_NODE_ADMIT_VISITOR_FUNCTION(RelogAtEventSpecifierSignalEdge);

LIBRELOG_AST_NODE_GET_TYPE_FUNCTION(RelogAtEventSpecifierSignalEdge);

// clang-format off
RelogAtEventSpecifierSignalEdge::RelogAtEventSpecifierSignalEdge(
	EdgeType edge_type_,
	std::shared_ptr<IRelogNode> signal_
) :
	RelogAtEventSpecifierSignal(signal_),
	edge_type(edge_type_)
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
	std::shared_ptr<IRelogNode> repeat_expr_
) :
	repeat_expr(repeat_expr_)
// clang-format on
{
}

LIBRELOG_AST_NODE_ADMIT_VISITOR_FUNCTION(RelogGenerate);

LIBRELOG_AST_NODE_GET_TYPE_FUNCTION(RelogGenerate);

// clang-format off
RelogGenerate::RelogGenerate(
	std::shared_ptr<IRelogNode> genvar_
) :
	genvar(genvar_)
// clang-format on
{
}

LIBRELOG_AST_NODE_ADMIT_VISITOR_FUNCTION(RelogModuleInstantiation);

LIBRELOG_AST_NODE_GET_TYPE_FUNCTION(RelogModuleInstantiation);

// clang-format off
RelogModuleInstantiation::RelogModuleInstantiation(
	std::shared_ptr<IRelogNode> module_identifier_,
	std::shared_ptr<IRelogNode> instance_identifier_,
	std::vector<std::shared_ptr<IRelogNode>> parameters_,
	std::vector<std::shared_ptr<IRelogNode>> connections_
) :
	module_identifier(module_identifier_),
	instance_identifier(instance_identifier_),
	parameters(parameters_),
	connections(connections_)
// clang-format on
{
}

LIBRELOG_AST_NODE_ADMIT_VISITOR_FUNCTION(RelogModuleParameterNamed);

LIBRELOG_AST_NODE_GET_TYPE_FUNCTION(RelogModuleParameterNamed);

// clang-format off
RelogModuleParameterNamed::RelogModuleParameterNamed(
	std::shared_ptr<IRelogNode> identifier_,
	std::shared_ptr<IRelogNode> expr_
) :
	identifier(identifier_),
	expr(expr_)
// clang-format on
{
}

LIBRELOG_AST_NODE_ADMIT_VISITOR_FUNCTION(RelogModuleConnectionNamed);

LIBRELOG_AST_NODE_GET_TYPE_FUNCTION(RelogModuleConnectionNamed);

// clang-format off
RelogModuleConnectionNamed::RelogModuleConnectionNamed(
	std::shared_ptr<IRelogNode> identifier_,
	std::shared_ptr<IRelogNode> expr_
) :
	identifier(identifier_),
	expr(expr_)
// clang-format on
{
}

LIBRELOG_AST_NODE_ADMIT_VISITOR_FUNCTION(RelogDelayStatement);

LIBRELOG_AST_NODE_GET_TYPE_FUNCTION(RelogDelayStatement);

// clang-format off
RelogDelayStatement::RelogDelayStatement(
	std::shared_ptr<IRelogNode> delay_,
	std::optional<std::shared_ptr<IRelogNode>> body_
) :
	delay(delay_),
	body(body_)
// clang-format on
{
}

LIBRELOG_AST_NODE_ADMIT_VISITOR_FUNCTION(RelogDeclarationList);

LIBRELOG_AST_NODE_GET_TYPE_FUNCTION(RelogDeclarationList);

// clang-format off
RelogDeclarationList::RelogDeclarationList(
	std::shared_ptr<IRelogNode> type_,
	std::optional<
		std::pair<
			std::shared_ptr<IRelogNode>,
			std::shared_ptr<IRelogNode>
		>
	> range_,
	std::vector<std::shared_ptr<IRelogNode>> declarations_
) :
	type(type_),
	range(range_),
	declarations(declarations_)
// clang-format on
{
}

LIBRELOG_AST_NODE_ADMIT_VISITOR_FUNCTION(RelogAssignment);

LIBRELOG_AST_NODE_GET_TYPE_FUNCTION(RelogAssignment);

// clang-format off
RelogAssignment::RelogAssignment(
	AssignmentType assignment_type_,
	std::shared_ptr<IRelogNode> lvalue_,
	std::shared_ptr<IRelogNode> expr_
) :
	assignment_type(assignment_type_),
	lvalue(lvalue_),
	expr(expr_)
// clang-format on
{
}

LIBRELOG_AST_NODE_ADMIT_VISITOR_FUNCTION(RelogLoopAssignment);

LIBRELOG_AST_NODE_GET_TYPE_FUNCTION(RelogLoopAssignment);

// clang-format off
RelogLoopAssignment::RelogLoopAssignment(
	std::shared_ptr<IRelogNode> lvalue_,
	std::shared_ptr<IRelogNode> expr_
) :
	RelogAssignment(
		AssignmentType::BLOCKING,
		lvalue_,
		expr_
	)
// clang-format on
{
}

LIBRELOG_AST_NODE_ADMIT_VISITOR_FUNCTION(RelogDeclarationAssignment);

LIBRELOG_AST_NODE_GET_TYPE_FUNCTION(RelogDeclarationAssignment);

LIBRELOG_AST_NODE_ADMIT_VISITOR_FUNCTION(RelogModifiedValue);

LIBRELOG_AST_NODE_GET_TYPE_FUNCTION(RelogModifiedValue);

// clang-format off
RelogModifiedValue::RelogModifiedValue(
	std::shared_ptr<IRelogNode> modifier_,
	std::shared_ptr<IRelogNode> value_
) :
	modifier(modifier_),
	value(value_)
// clang-format on
{
}

LIBRELOG_AST_NODE_ADMIT_VISITOR_FUNCTION(RelogValueModifier);

LIBRELOG_AST_NODE_GET_TYPE_FUNCTION(RelogValueModifier);

LIBRELOG_AST_NODE_ADMIT_VISITOR_FUNCTION(RelogValueModifierDelay);

LIBRELOG_AST_NODE_GET_TYPE_FUNCTION(RelogValueModifierDelay);

// clang-format off
RelogValueModifierDelay::RelogValueModifierDelay(
	std::shared_ptr<IRelogNode> delay_
) :
	delay(delay_)
// clang-format on
{
}

LIBRELOG_AST_NODE_ADMIT_VISITOR_FUNCTION(RelogValueModifierRepeated);

LIBRELOG_AST_NODE_GET_TYPE_FUNCTION(RelogValueModifierRepeated);

// clang-format off
RelogValueModifierRepeated::RelogValueModifierRepeated(
	std::shared_ptr<IRelogNode> repeat_expr_,
	std::shared_ptr<IRelogNode> modifier_
) :
	repeat_expr(repeat_expr_),
	modifier(modifier_)
// clang-format on
{
}

LIBRELOG_AST_NODE_ADMIT_VISITOR_FUNCTION(RelogValueModifierAtEventSpecifierList);

LIBRELOG_AST_NODE_GET_TYPE_FUNCTION(RelogValueModifierAtEventSpecifierList);

// clang-format off
RelogValueModifierAtEventSpecifierList::RelogValueModifierAtEventSpecifierList(
	std::vector<std::shared_ptr<IRelogNode>> events_
) :
	events(events_)
// clang-format on
{
}

LIBRELOG_AST_NODE_ADMIT_VISITOR_FUNCTION(RelogUnaryOperator);

LIBRELOG_AST_NODE_GET_TYPE_FUNCTION(RelogUnaryOperator);

// clang-format off
RelogUnaryOperator::RelogUnaryOperator(
	OperatorType op_type_,
	std::shared_ptr<IRelogNode> operand_
) :
	op_type(op_type_),
	operand(operand_)
// clang-format on
{
}

LIBRELOG_AST_NODE_ADMIT_VISITOR_FUNCTION(RelogBinaryOperator);

LIBRELOG_AST_NODE_GET_TYPE_FUNCTION(RelogBinaryOperator);

// clang-format off
RelogBinaryOperator::RelogBinaryOperator(
	OperatorType op_type_,
	std::shared_ptr<IRelogNode> operand1_,
	std::shared_ptr<IRelogNode> operand2_
) :
	op_type(op_type_),
	operand1(operand1_),
	operand2(operand2_)
// clang-format on
{
}

LIBRELOG_AST_NODE_ADMIT_VISITOR_FUNCTION(RelogTernaryConditional);

LIBRELOG_AST_NODE_GET_TYPE_FUNCTION(RelogTernaryConditional);

// clang-format off
RelogTernaryConditional::RelogTernaryConditional(
	std::shared_ptr<IRelogNode> condition_,
	std::shared_ptr<IRelogNode> if_expr_,
	std::shared_ptr<IRelogNode> else_expr_
) :
	condition(condition_),
	if_expr(if_expr_),
	else_expr(else_expr_)
// clang-format on
{
}

LIBRELOG_AST_NODE_ADMIT_VISITOR_FUNCTION(RelogIdentifier);

LIBRELOG_AST_NODE_GET_TYPE_FUNCTION(RelogIdentifier);

// clang-format off
RelogIdentifier::RelogIdentifier(
	std::string identifier_
) :
	identifier(identifier_)
// clang-format on
{
}

LIBRELOG_AST_NODE_ADMIT_VISITOR_FUNCTION(RelogNumberUnsigned);

LIBRELOG_AST_NODE_GET_TYPE_FUNCTION(RelogNumberUnsigned);

// clang-format off
RelogNumberUnsigned::RelogNumberUnsigned(
	unsigned int number_
) :
	number(number_)
// clang-format on
{
}

LIBRELOG_AST_NODE_ADMIT_VISITOR_FUNCTION(RelogNumberBased);

LIBRELOG_AST_NODE_GET_TYPE_FUNCTION(RelogNumberBased);

// clang-format off
RelogNumberBased::RelogNumberBased(
	unsigned int bit_count_,
	char base_,
	std::string number_
) :
	bit_count(bit_count_),
	base(base_),
	number(number_)
// clang-format on
{
}

LIBRELOG_AST_NODE_ADMIT_VISITOR_FUNCTION(RelogNumberReal);

LIBRELOG_AST_NODE_GET_TYPE_FUNCTION(RelogNumberReal);

// clang-format off
RelogNumberReal::RelogNumberReal(
	double number_
) :
	number(number_)
// clang-format on
{
}

LIBRELOG_AST_NODE_ADMIT_VISITOR_FUNCTION(RelogString);

LIBRELOG_AST_NODE_GET_TYPE_FUNCTION(RelogString);

// clang-format off
RelogString::RelogString(
	std::string string_
) :
	string(string_)
// clang-format on
{
}

} // namespace librelog::ast
