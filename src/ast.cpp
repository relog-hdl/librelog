#include "librelog/ast.hpp"

#include "librelog/scope.hpp"

#include <cassert>

namespace librelog::ast
{

std::shared_ptr<IRelogNode> shared_nullptr = nullptr;

LIBRELOG_AST_NODE_GET_TYPE_FUNCTION(IRelogNode);

void
IRelogNode::setScope(std::shared_ptr<librelog::scope::RelogScope> scope)
{
	m_scope = scope;
	m_symbol_table = scope->m_symbol_table;
}

LIBRELOG_AST_NODE_ADMIT_VISITOR_FUNCTION(RelogModuleDeclaration);

LIBRELOG_AST_NODE_ADMIT_VISITOR_TO_CHILDREN_FUNCTION_HEADER(RelogModuleDeclaration)
{
	m_identifier->admit(visitor);
	for(auto&& parameter : m_parameters)
		parameter->admit(visitor);
	for(auto&& connection : m_connections)
		connection->admit(visitor);
}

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

LIBRELOG_AST_NODE_ADMIT_VISITOR_TO_CHILDREN_FUNCTION_HEADER(RelogModuleDefinition)
{
	m_identifier->admit(visitor);
	for(auto&& parameter : m_parameters)
		parameter->admit(visitor);
	for(auto&& connection : m_connections)
		connection->admit(visitor);
	m_body->admit(visitor);
}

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

LIBRELOG_AST_NODE_ADMIT_VISITOR_TO_CHILDREN_FUNCTION_HEADER(RelogModuleParameterDeclaration)
{
	m_identifier->admit(visitor);
	m_default_expr->admit(visitor);
}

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

LIBRELOG_AST_NODE_ADMIT_VISITOR_TO_CHILDREN_FUNCTION_HEADER(RelogModuleConnectionDeclaration)
{
	m_type->admit(visitor);
	if(m_range.has_value())
	{
		m_range.value().first->admit(visitor);
		m_range.value().second->admit(visitor);
	}
	m_identifier->admit(visitor);
}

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

LIBRELOG_AST_NODE_ADMIT_VISITOR_TO_CHILDREN_FUNCTION_HEADER(RelogModuleConnectionDeclarationAssignment)
{
	m_type->admit(visitor);
	if(m_range.has_value())
	{
		m_range.value().first->admit(visitor);
		m_range.value().second->admit(visitor);
	}
	m_identifier->admit(visitor);
	m_expr->admit(visitor);
}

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

LIBRELOG_AST_NODE_ADMIT_VISITOR_TO_CHILDREN_FUNCTION_HEADER(RelogStatementList)
{
	for(auto&& statement : m_statements)
		statement->admit(visitor);
}

LIBRELOG_AST_NODE_GET_TYPE_FUNCTION(RelogStatementList);

LIBRELOG_AST_NODE_ADMIT_VISITOR_FUNCTION(RelogTopLevelStatementList);

LIBRELOG_AST_NODE_ADMIT_VISITOR_TO_CHILDREN_FUNCTION_HEADER(RelogTopLevelStatementList)
{
	for(auto&& statement : m_statements)
		statement->admit(visitor);
}

LIBRELOG_AST_NODE_GET_TYPE_FUNCTION(RelogTopLevelStatementList);

LIBRELOG_AST_NODE_ADMIT_VISITOR_FUNCTION(RelogIfConditional);

LIBRELOG_AST_NODE_ADMIT_VISITOR_TO_CHILDREN_FUNCTION_HEADER(RelogIfConditional)
{
	m_condition->admit(visitor);
	m_if_body->admit(visitor);
	m_else_body->admit(visitor);
}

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

LIBRELOG_AST_NODE_ADMIT_VISITOR_TO_CHILDREN_FUNCTION_HEADER(RelogSwitchConditional)
{
	m_switch_expr->admit(visitor);
	for(auto&& case_stmt : m_cases)
		case_stmt->admit(visitor);
}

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

LIBRELOG_AST_NODE_ADMIT_VISITOR_TO_CHILDREN_FUNCTION_HEADER(RelogSwitchCase)
{
	for(auto&& condition : m_conditions)
		condition->admit(visitor);
	m_body->admit(visitor);
}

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

LIBRELOG_AST_NODE_ADMIT_VISITOR_TO_CHILDREN_FUNCTION_HEADER(RelogWhileLoop)
{
	m_condition->admit(visitor);
	m_body->admit(visitor);
}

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

LIBRELOG_AST_NODE_ADMIT_VISITOR_TO_CHILDREN_FUNCTION_HEADER(RelogForLoop)
{
	m_intial_assingment->admit(visitor);
	m_condition->admit(visitor);
	m_repeating_assignment->admit(visitor);
	m_body->admit(visitor);
}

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

LIBRELOG_AST_NODE_ADMIT_VISITOR_TO_CHILDREN_FUNCTION_HEADER(RelogAtEvent)
{
	for(auto&& event : m_events)
		event->admit(visitor);
}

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

LIBRELOG_AST_NODE_ADMIT_VISITOR_TO_CHILDREN_FUNCTION_HEADER(RelogAtEvery)
{
	for(auto&& event : m_events)
		event->admit(visitor);
	m_body->admit(visitor);
}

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

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wunused-parameter"
LIBRELOG_AST_NODE_ADMIT_VISITOR_TO_CHILDREN_FUNCTION_HEADER(RelogAtEventSpecifier)
{
}
#pragma GCC diagnostic pop

LIBRELOG_AST_NODE_GET_TYPE_FUNCTION(RelogAtEventSpecifier);

LIBRELOG_AST_NODE_ADMIT_VISITOR_FUNCTION(RelogAtEventSpecifierSignal);

LIBRELOG_AST_NODE_ADMIT_VISITOR_TO_CHILDREN_FUNCTION_HEADER(RelogAtEventSpecifierSignal)
{
	m_signal->admit(visitor);
}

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

LIBRELOG_AST_NODE_ADMIT_VISITOR_TO_CHILDREN_FUNCTION_HEADER(RelogAtEventSpecifierSignalEdge)
{
	m_signal->admit(visitor);
}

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

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wunused-parameter"
LIBRELOG_AST_NODE_ADMIT_VISITOR_TO_CHILDREN_FUNCTION_HEADER(RelogAtEventSpecifierInit)
{
}
#pragma GCC diagnostic pop

LIBRELOG_AST_NODE_GET_TYPE_FUNCTION(RelogAtEventSpecifierInit);

LIBRELOG_AST_NODE_ADMIT_VISITOR_FUNCTION(RelogAtEventSpecifierAuto);

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wunused-parameter"
LIBRELOG_AST_NODE_ADMIT_VISITOR_TO_CHILDREN_FUNCTION_HEADER(RelogAtEventSpecifierAuto)
{
}
#pragma GCC diagnostic pop

LIBRELOG_AST_NODE_GET_TYPE_FUNCTION(RelogAtEventSpecifierAuto);

LIBRELOG_AST_NODE_ADMIT_VISITOR_FUNCTION(RelogRepeat);

LIBRELOG_AST_NODE_ADMIT_VISITOR_TO_CHILDREN_FUNCTION_HEADER(RelogRepeat)
{
	m_repeat_expr->admit(visitor);
	m_body->admit(visitor);
}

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

LIBRELOG_AST_NODE_ADMIT_VISITOR_TO_CHILDREN_FUNCTION_HEADER(RelogGenerate)
{
	m_genvar->admit(visitor);
	m_body->admit(visitor);
}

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

LIBRELOG_AST_NODE_ADMIT_VISITOR_TO_CHILDREN_FUNCTION_HEADER(RelogModuleInstantiation)
{
	m_module_identifier->admit(visitor);
	m_instance_identifier->admit(visitor);
	for(auto&& parameter : m_parameters)
		parameter->admit(visitor);
	for(auto&& connection : m_connections)
		connection->admit(visitor);
}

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

LIBRELOG_AST_NODE_ADMIT_VISITOR_TO_CHILDREN_FUNCTION_HEADER(RelogModuleParameterNamed)
{
	m_identifier->admit(visitor);
	m_expr->admit(visitor);
}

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

LIBRELOG_AST_NODE_ADMIT_VISITOR_TO_CHILDREN_FUNCTION_HEADER(RelogModuleConnectionNamed)
{
	m_identifier->admit(visitor);
	m_expr->admit(visitor);
}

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

LIBRELOG_AST_NODE_ADMIT_VISITOR_TO_CHILDREN_FUNCTION_HEADER(RelogDelayStatement)
{
	m_delay->admit(visitor);
	m_body->admit(visitor);
}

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

LIBRELOG_AST_NODE_ADMIT_VISITOR_TO_CHILDREN_FUNCTION_HEADER(RelogDeclarationList)
{
	m_type->admit(visitor);
	if(m_range.has_value())
	{
		m_range.value().first->admit(visitor);
		m_range.value().second->admit(visitor);
	}
	for(auto&& declaration : m_declarations)
		declaration->admit(visitor);
}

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

LIBRELOG_AST_NODE_ADMIT_VISITOR_TO_CHILDREN_FUNCTION_HEADER(RelogAssignment)
{
	m_lvalue->admit(visitor);
	m_expr->admit(visitor);
}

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

LIBRELOG_AST_NODE_ADMIT_VISITOR_TO_CHILDREN_FUNCTION_HEADER(RelogLoopAssignment)
{
	m_lvalue->admit(visitor);
	m_expr->admit(visitor);
}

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

LIBRELOG_AST_NODE_ADMIT_VISITOR_TO_CHILDREN_FUNCTION_HEADER(RelogDeclarationAssignment)
{
	m_lvalue->admit(visitor);
	m_expr->admit(visitor);
}

LIBRELOG_AST_NODE_GET_TYPE_FUNCTION(RelogDeclarationAssignment);

LIBRELOG_AST_NODE_ADMIT_VISITOR_FUNCTION(RelogSelect);

LIBRELOG_AST_NODE_ADMIT_VISITOR_TO_CHILDREN_FUNCTION_HEADER(RelogSelect)
{
	m_target->admit(visitor);
}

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

LIBRELOG_AST_NODE_ADMIT_VISITOR_TO_CHILDREN_FUNCTION_HEADER(RelogBitSelect)
{
	m_target->admit(visitor);
	m_expr->admit(visitor);
}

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

LIBRELOG_AST_NODE_ADMIT_VISITOR_TO_CHILDREN_FUNCTION_HEADER(RelogPartSelect)
{
	m_target->admit(visitor);
	m_range.first->admit(visitor);
	m_range.second->admit(visitor);
}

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

LIBRELOG_AST_NODE_ADMIT_VISITOR_TO_CHILDREN_FUNCTION_HEADER(RelogConcatenation)
{
	for(auto&& target : m_targets)
		target->admit(visitor);
}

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

LIBRELOG_AST_NODE_ADMIT_VISITOR_TO_CHILDREN_FUNCTION_HEADER(RelogReplication)
{
	m_replication_expr->admit(visitor);
	for(auto&& target : m_targets)
		target->admit(visitor);
}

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

LIBRELOG_AST_NODE_ADMIT_VISITOR_TO_CHILDREN_FUNCTION_HEADER(RelogModifiedValue)
{
	m_modifier->admit(visitor);
	m_value->admit(visitor);
}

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

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wunused-parameter"
LIBRELOG_AST_NODE_ADMIT_VISITOR_TO_CHILDREN_FUNCTION_HEADER(RelogValueModifier)
{
}
#pragma GCC diagnostic pop

LIBRELOG_AST_NODE_GET_TYPE_FUNCTION(RelogValueModifier);

LIBRELOG_AST_NODE_ADMIT_VISITOR_FUNCTION(RelogValueModifierDelay);

LIBRELOG_AST_NODE_ADMIT_VISITOR_TO_CHILDREN_FUNCTION_HEADER(RelogValueModifierDelay)
{
	m_delay->admit(visitor);
}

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

LIBRELOG_AST_NODE_ADMIT_VISITOR_TO_CHILDREN_FUNCTION_HEADER(RelogValueModifierRepeated)
{
	m_repeat_expr->admit(visitor);
	m_modifier->admit(visitor);
}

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

LIBRELOG_AST_NODE_ADMIT_VISITOR_TO_CHILDREN_FUNCTION_HEADER(RelogValueModifierAtEventSpecifierList)
{
	for(auto&& event : m_events)
		event->admit(visitor);
}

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

LIBRELOG_AST_NODE_ADMIT_VISITOR_TO_CHILDREN_FUNCTION_HEADER(RelogUnaryOperator)
{
	m_operand->admit(visitor);
}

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

LIBRELOG_AST_NODE_ADMIT_VISITOR_TO_CHILDREN_FUNCTION_HEADER(RelogBinaryOperator)
{
	m_operand1->admit(visitor);
	m_operand2->admit(visitor);
}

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

LIBRELOG_AST_NODE_ADMIT_VISITOR_TO_CHILDREN_FUNCTION_HEADER(RelogTernaryConditional)
{
	m_condition->admit(visitor);
	m_if_expr->admit(visitor);
	m_else_expr->admit(visitor);
}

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

LIBRELOG_AST_NODE_ADMIT_VISITOR_FUNCTION(RelogType);

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wunused-parameter"
LIBRELOG_AST_NODE_ADMIT_VISITOR_TO_CHILDREN_FUNCTION_HEADER(RelogType)
{
}
#pragma GCC diagnostic pop

LIBRELOG_AST_NODE_GET_TYPE_FUNCTION(RelogType);

LIBRELOG_AST_NODE_ADMIT_VISITOR_FUNCTION(RelogLogicType);

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wunused-parameter"
LIBRELOG_AST_NODE_ADMIT_VISITOR_TO_CHILDREN_FUNCTION_HEADER(RelogLogicType)
{
}
#pragma GCC diagnostic pop

LIBRELOG_AST_NODE_GET_TYPE_FUNCTION(RelogLogicType);

// clang-format off
RelogLogicType::RelogLogicType(
	LogicType type
) :
	m_type(type)
// clang-format on
{
}

LIBRELOG_AST_NODE_ADMIT_VISITOR_FUNCTION(RelogNamedType);

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wunused-parameter"
LIBRELOG_AST_NODE_ADMIT_VISITOR_TO_CHILDREN_FUNCTION_HEADER(RelogNamedType)
{
}
#pragma GCC diagnostic pop

LIBRELOG_AST_NODE_GET_TYPE_FUNCTION(RelogNamedType);

// clang-format off
RelogNamedType::RelogNamedType(
	std::string type_name
) :
	m_type_name(type_name)
// clang-format on
{
}

LIBRELOG_AST_NODE_ADMIT_VISITOR_FUNCTION(RelogIdentifier);

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wunused-parameter"
LIBRELOG_AST_NODE_ADMIT_VISITOR_TO_CHILDREN_FUNCTION_HEADER(RelogIdentifier)
{
}
#pragma GCC diagnostic pop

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

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wunused-parameter"
LIBRELOG_AST_NODE_ADMIT_VISITOR_TO_CHILDREN_FUNCTION_HEADER(RelogNumberUnsigned)
{
}
#pragma GCC diagnostic pop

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

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wunused-parameter"
LIBRELOG_AST_NODE_ADMIT_VISITOR_TO_CHILDREN_FUNCTION_HEADER(RelogNumberBased)
{
}
#pragma GCC diagnostic pop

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

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wunused-parameter"
LIBRELOG_AST_NODE_ADMIT_VISITOR_TO_CHILDREN_FUNCTION_HEADER(RelogNumberReal)
{
}
#pragma GCC diagnostic pop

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

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wunused-parameter"
LIBRELOG_AST_NODE_ADMIT_VISITOR_TO_CHILDREN_FUNCTION_HEADER(RelogString)
{
}
#pragma GCC diagnostic pop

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
