#include <librelog/ast/ast.hpp>

#include <librelog/scope/scope.hpp>
#include <librelog/symbol/symbol.hpp>

#include <cassert>

namespace librelog::ast
{

LIBRELOG_AST_NODE_GET_TYPE_FUNCTION(IRelogNode);

LIBRELOG_AST_NODE_GET_TYPE_FUNCTION(IRelogStatement);

LIBRELOG_AST_NODE_GET_TYPE_FUNCTION(IRelogExpression);

void
IRelogNode::setScope(librelogstd::synced_ptr<librelog::scope::RelogScope> scope)
{
	m_scope = scope;
	m_symbol_table = scope->m_symbol_table;
}

LIBRELOG_AST_NODE_ADMIT_VISITOR_FUNCTION(RelogModuleDeclaration);

LIBRELOG_AST_NODE_ADMIT_VISITOR_TO_CHILDREN_FUNCTION_HEADER(RelogModuleDeclaration)
{
	m_decl_type->admit(visitor);
	for(auto&& parameter : m_parameters)
		parameter->admit(visitor);
	for(auto&& connection : m_connections)
		connection->admit(visitor);
}

LIBRELOG_AST_NODE_GET_TYPE_FUNCTION(RelogModuleDeclaration);

// clang-format off
RelogModuleDeclaration::RelogModuleDeclaration(
	librelogstd::synced_ptr<RelogNamedType> decl_type,
	std::vector<librelogstd::synced_ptr<RelogModuleParameterDeclaration>> parameters,
	std::vector<librelogstd::synced_ptr<RelogModuleConnectionDeclaration>> connections
) :
	m_decl_type(decl_type),
	m_parameters(parameters),
	m_connections(connections)
// clang-format on
{
}

LIBRELOG_AST_NODE_ADMIT_VISITOR_FUNCTION(RelogModuleDefinition);

LIBRELOG_AST_NODE_ADMIT_VISITOR_TO_CHILDREN_FUNCTION_HEADER(RelogModuleDefinition)
{
	m_defn_type->admit(visitor);
	for(auto&& parameter : m_parameters)
		parameter->admit(visitor);
	for(auto&& connection : m_connections)
		connection->admit(visitor);
	m_body->admit(visitor);
}

LIBRELOG_AST_NODE_GET_TYPE_FUNCTION(RelogModuleDefinition);

// clang-format off
RelogModuleDefinition::RelogModuleDefinition(
	librelogstd::synced_ptr<RelogNamedType> defn_type,
	std::vector<librelogstd::synced_ptr<RelogModuleParameterDeclaration>> parameters,
	std::vector<librelogstd::synced_ptr<RelogModuleConnectionDeclaration>> connections,
	librelogstd::synced_ptr<RelogStatementList> body
) :
	m_defn_type(defn_type),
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
	librelogstd::synced_ptr<RelogParameterIdentifier> identifier,
	librelogstd::synced_ptr<IRelogExpression> default_expr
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
	m_identifier->admit(visitor);
}

LIBRELOG_AST_NODE_GET_TYPE_FUNCTION(RelogModuleConnectionDeclaration);

// clang-format off
RelogModuleConnectionDeclaration::RelogModuleConnectionDeclaration(
	librelogstd::synced_ptr<IRelogType> type,
	librelogstd::synced_ptr<RelogEntityIdentifier> identifier
) :
	m_type(type),
	m_identifier(identifier)
// clang-format on
{
}

LIBRELOG_AST_NODE_ADMIT_VISITOR_FUNCTION(RelogModuleConnectionDeclarationAssignment);

LIBRELOG_AST_NODE_ADMIT_VISITOR_TO_CHILDREN_FUNCTION_HEADER(RelogModuleConnectionDeclarationAssignment)
{
	m_type->admit(visitor);
	m_identifier->admit(visitor);
	m_expr->admit(visitor);
}

LIBRELOG_AST_NODE_GET_TYPE_FUNCTION(RelogModuleConnectionDeclarationAssignment);

// clang-format off
RelogModuleConnectionDeclarationAssignment::RelogModuleConnectionDeclarationAssignment(
	librelogstd::synced_ptr<IRelogType> type,
	librelogstd::synced_ptr<RelogEntityIdentifier> identifier,
	AssignmentType assignment_type,
	librelogstd::synced_ptr<IRelogExpression> expr
) :
	RelogModuleConnectionDeclaration(
		type,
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
	librelogstd::synced_ptr<IRelogExpression> condition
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
	librelogstd::synced_ptr<IRelogExpression> switch_expr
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
	std::vector<librelogstd::synced_ptr<IRelogExpression>> conditions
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
	librelogstd::synced_ptr<IRelogExpression> condition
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
	librelogstd::synced_ptr<RelogLoopAssignment> intial_assingment,
	librelogstd::synced_ptr<IRelogExpression> condition,
	librelogstd::synced_ptr<RelogLoopAssignment> repeating_assignment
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
	std::vector<librelogstd::synced_ptr<IRelogAtEventSpecifier>> events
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
	std::vector<librelogstd::synced_ptr<IRelogAtEventSpecifier>> events,
	librelogstd::synced_ptr<RelogStatementList> body
) :
	m_events(events),
	m_body(body)
// clang-format on
{
}

LIBRELOG_AST_NODE_GET_TYPE_FUNCTION(IRelogAtEventSpecifier);

LIBRELOG_AST_NODE_ADMIT_VISITOR_FUNCTION(RelogAtEventSpecifierSignal);

LIBRELOG_AST_NODE_ADMIT_VISITOR_TO_CHILDREN_FUNCTION_HEADER(RelogAtEventSpecifierSignal)
{
	m_signal->admit(visitor);
}

LIBRELOG_AST_NODE_GET_TYPE_FUNCTION(RelogAtEventSpecifierSignal);

// clang-format off
RelogAtEventSpecifierSignal::RelogAtEventSpecifierSignal(
	librelogstd::synced_ptr<IRelogExpression> signal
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
	librelogstd::synced_ptr<IRelogExpression> signal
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
	librelogstd::synced_ptr<IRelogExpression> repeat_expr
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
	librelogstd::synced_ptr<RelogGenvarIdentifier> genvar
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
	librelogstd::synced_ptr<IRelogType> module_identifier,
	librelogstd::synced_ptr<RelogEntityIdentifier> instance_identifier,
	std::vector<librelogstd::synced_ptr<IRelogNode>> parameters,
	std::vector<librelogstd::synced_ptr<IRelogNode>> connections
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
	librelogstd::synced_ptr<RelogParameterIdentifier> identifier,
	librelogstd::synced_ptr<IRelogExpression> expr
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
	librelogstd::synced_ptr<RelogEntityIdentifier> identifier,
	librelogstd::synced_ptr<IRelogExpression> expr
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
	librelogstd::synced_ptr<IRelogExpression> delay,
	librelogstd::synced_ptr<RelogStatementList> body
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
	for(auto&& declaration : m_declarations)
		declaration->admit(visitor);
}

LIBRELOG_AST_NODE_GET_TYPE_FUNCTION(RelogDeclarationList);

// clang-format off
RelogDeclarationList::RelogDeclarationList(
	librelogstd::synced_ptr<IRelogType> type,
	std::vector<librelogstd::synced_ptr<IRelogNode>> declarations
) :
	m_type(type),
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
	librelogstd::synced_ptr<IRelogExpression> lvalue,
	librelogstd::synced_ptr<IRelogExpression> expr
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
	librelogstd::synced_ptr<IRelogExpression> lvalue,
	librelogstd::synced_ptr<IRelogExpression> expr
) :
	m_lvalue(lvalue),
	m_expr(expr)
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

// clang-format off
RelogDeclarationAssignment::RelogDeclarationAssignment(
	AssignmentType assignment_type,
	librelogstd::synced_ptr<IRelogExpression> lvalue,
	librelogstd::synced_ptr<IRelogExpression> expr
) :
	m_assignment_type(assignment_type),
	m_lvalue(lvalue),
	m_expr(expr)
// clang-format on
{
}

LIBRELOG_AST_NODE_GET_TYPE_FUNCTION(IRelogSelect);

// clang-format off
IRelogSelect::IRelogSelect(
	librelogstd::synced_ptr<IRelogExpression> target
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

	if(m_type)
		m_type->admit(visitor);
}

LIBRELOG_AST_NODE_GET_TYPE_FUNCTION(RelogBitSelect);

LIBRELOG_AST_EXPRESSION_GET_EXPR_TYPE_FUNCTION_HEADER(RelogBitSelect)
{
	return m_type;
}

// clang-format off
RelogBitSelect::RelogBitSelect(
	librelogstd::synced_ptr<IRelogExpression> target,
	librelogstd::synced_ptr<IRelogExpression> expr
) :
	IRelogSelect(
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
	m_start->admit(visitor);
	m_end->admit(visitor);

	if(m_type)
		m_type->admit(visitor);
}

LIBRELOG_AST_NODE_GET_TYPE_FUNCTION(RelogPartSelect);

LIBRELOG_AST_EXPRESSION_GET_EXPR_TYPE_FUNCTION_HEADER(RelogPartSelect)
{
	return m_type;
}

// clang-format off
RelogPartSelect::RelogPartSelect(
	librelogstd::synced_ptr<IRelogExpression> target,
	PartSelectType part_select_type,
	librelogstd::synced_ptr<IRelogExpression> start,
	librelogstd::synced_ptr<IRelogExpression> end
) :
	IRelogSelect(
		target
	),
	m_part_select_type(part_select_type),
	m_start(start),
	m_end(end)
// clang-format on
{
}

LIBRELOG_AST_NODE_ADMIT_VISITOR_FUNCTION(RelogConcatenation);

LIBRELOG_AST_NODE_ADMIT_VISITOR_TO_CHILDREN_FUNCTION_HEADER(RelogConcatenation)
{
	for(auto&& target : m_targets)
		target->admit(visitor);

	if(m_type)
		m_type->admit(visitor);
}

LIBRELOG_AST_NODE_GET_TYPE_FUNCTION(RelogConcatenation);

LIBRELOG_AST_EXPRESSION_GET_EXPR_TYPE_FUNCTION_HEADER(RelogConcatenation)
{
	return m_type;
}

// clang-format off
RelogConcatenation::RelogConcatenation(
	std::vector<librelogstd::synced_ptr<IRelogExpression>> targets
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

	if(m_type)
		m_type->admit(visitor);
}

LIBRELOG_AST_NODE_GET_TYPE_FUNCTION(RelogReplication);

LIBRELOG_AST_EXPRESSION_GET_EXPR_TYPE_FUNCTION_HEADER(RelogReplication)
{
	return m_type;
}

// clang-format off
RelogReplication::RelogReplication(
	librelogstd::synced_ptr<IRelogExpression> replication_expr,
	std::vector<librelogstd::synced_ptr<IRelogExpression>> targets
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

	if(m_type)
		m_type->admit(visitor);
}

LIBRELOG_AST_NODE_GET_TYPE_FUNCTION(RelogModifiedValue);

LIBRELOG_AST_EXPRESSION_GET_EXPR_TYPE_FUNCTION_HEADER(RelogModifiedValue)
{
	return m_type;
}

// clang-format off
RelogModifiedValue::RelogModifiedValue(
	librelogstd::synced_ptr<IRelogValueModifier> modifier,
	librelogstd::synced_ptr<IRelogExpression> value
) :
	m_modifier(modifier),
	m_value(value)
// clang-format on
{
}

LIBRELOG_AST_NODE_GET_TYPE_FUNCTION(IRelogValueModifier);

LIBRELOG_AST_NODE_ADMIT_VISITOR_FUNCTION(RelogValueModifierDelay);

LIBRELOG_AST_NODE_ADMIT_VISITOR_TO_CHILDREN_FUNCTION_HEADER(RelogValueModifierDelay)
{
	m_delay->admit(visitor);
}

LIBRELOG_AST_NODE_GET_TYPE_FUNCTION(RelogValueModifierDelay);

// clang-format off
RelogValueModifierDelay::RelogValueModifierDelay(
	librelogstd::synced_ptr<IRelogExpression> delay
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
	librelogstd::synced_ptr<IRelogExpression> repeat_expr,
	librelogstd::synced_ptr<IRelogValueModifier> modifier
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
	std::vector<librelogstd::synced_ptr<IRelogAtEventSpecifier>> events
) :
	m_events(events)
// clang-format on
{
}

LIBRELOG_AST_NODE_ADMIT_VISITOR_FUNCTION(RelogUnaryOperator);

LIBRELOG_AST_NODE_ADMIT_VISITOR_TO_CHILDREN_FUNCTION_HEADER(RelogUnaryOperator)
{
	m_operand->admit(visitor);

	if(m_type)
		m_type->admit(visitor);
}

LIBRELOG_AST_NODE_GET_TYPE_FUNCTION(RelogUnaryOperator);

LIBRELOG_AST_EXPRESSION_GET_EXPR_TYPE_FUNCTION_HEADER(RelogUnaryOperator)
{
	return m_type;
}

// clang-format off
RelogUnaryOperator::RelogUnaryOperator(
	OperatorType op_type,
	librelogstd::synced_ptr<IRelogExpression> operand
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

	if(m_type)
		m_type->admit(visitor);
}

LIBRELOG_AST_NODE_GET_TYPE_FUNCTION(RelogBinaryOperator);

LIBRELOG_AST_EXPRESSION_GET_EXPR_TYPE_FUNCTION_HEADER(RelogBinaryOperator)
{
	return m_type;
}

// clang-format off
RelogBinaryOperator::RelogBinaryOperator(
	OperatorType op_type,
	librelogstd::synced_ptr<IRelogExpression> operand1,
	librelogstd::synced_ptr<IRelogExpression> operand2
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

	if(m_type)
		m_type->admit(visitor);
}

LIBRELOG_AST_NODE_GET_TYPE_FUNCTION(RelogTernaryConditional);

LIBRELOG_AST_EXPRESSION_GET_EXPR_TYPE_FUNCTION_HEADER(RelogTernaryConditional)
{
	return m_type;
}

// clang-format off
RelogTernaryConditional::RelogTernaryConditional(
	librelogstd::synced_ptr<IRelogExpression> condition,
	librelogstd::synced_ptr<IRelogExpression> if_expr,
	librelogstd::synced_ptr<IRelogExpression> else_expr
) :
	m_condition(condition),
	m_if_expr(if_expr),
	m_else_expr(else_expr)
// clang-format on
{
}

LIBRELOG_AST_NODE_GET_TYPE_FUNCTION(IRelogType);

LIBRELOG_AST_NODE_ADMIT_VISITOR_FUNCTION(RelogMagicType);

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wunused-parameter"
LIBRELOG_AST_NODE_ADMIT_VISITOR_TO_CHILDREN_FUNCTION_HEADER(RelogMagicType)
{
}
#pragma GCC diagnostic pop

LIBRELOG_AST_NODE_GET_TYPE_FUNCTION(RelogMagicType);

LIBRELOG_AST_NODE_ADMIT_VISITOR_FUNCTION(RelogDirectionalType);

LIBRELOG_AST_NODE_ADMIT_VISITOR_TO_CHILDREN_FUNCTION_HEADER(RelogDirectionalType)
{
	m_type->admit(visitor);
}

LIBRELOG_AST_NODE_GET_TYPE_FUNCTION(RelogDirectionalType);

// clang-format off
RelogDirectionalType::RelogDirectionalType(
	Direction direction,
	librelogstd::synced_ptr<IRelogType> type
) :
	m_direction(direction),
	m_type(type)
// clang-format on
{
}

LIBRELOG_AST_NODE_ADMIT_VISITOR_FUNCTION(RelogRangedType);

LIBRELOG_AST_NODE_ADMIT_VISITOR_TO_CHILDREN_FUNCTION_HEADER(RelogRangedType)
{
	m_start->admit(visitor);
	m_end->admit(visitor);
	m_type->admit(visitor);
}

LIBRELOG_AST_NODE_GET_TYPE_FUNCTION(RelogRangedType);

// clang-format off
RelogRangedType::RelogRangedType(
	librelogstd::synced_ptr<IRelogExpression> start,
	librelogstd::synced_ptr<IRelogExpression> end,
	librelogstd::synced_ptr<IRelogType> type
) :
	m_start(start),
	m_end(end),
	m_type(type)
// clang-format on
{
}

LIBRELOG_AST_NODE_ADMIT_VISITOR_FUNCTION(RelogNetType);

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wunused-parameter"
LIBRELOG_AST_NODE_ADMIT_VISITOR_TO_CHILDREN_FUNCTION_HEADER(RelogNetType)
{
}
#pragma GCC diagnostic pop

LIBRELOG_AST_NODE_GET_TYPE_FUNCTION(RelogNetType);

// clang-format off
RelogNetType::RelogNetType(
	NetType type
) :
	m_type(type)
// clang-format on
{
}

LIBRELOG_AST_NODE_ADMIT_VISITOR_FUNCTION(RelogVariableType);

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wunused-parameter"
LIBRELOG_AST_NODE_ADMIT_VISITOR_TO_CHILDREN_FUNCTION_HEADER(RelogVariableType)
{
}
#pragma GCC diagnostic pop

LIBRELOG_AST_NODE_GET_TYPE_FUNCTION(RelogVariableType);

// clang-format off
RelogVariableType::RelogVariableType(
	VariableType type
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

LIBRELOG_AST_NODE_ADMIT_VISITOR_FUNCTION(RelogAmbiguousIdentifier);

LIBRELOG_AST_NODE_ADMIT_VISITOR_TO_CHILDREN_FUNCTION_HEADER(RelogAmbiguousIdentifier)
{
	m_type->admit(visitor);
}

LIBRELOG_AST_NODE_GET_TYPE_FUNCTION(RelogAmbiguousIdentifier);

LIBRELOG_AST_EXPRESSION_GET_EXPR_TYPE_FUNCTION_HEADER(RelogAmbiguousIdentifier)
{
	return m_type;
}

// clang-format off
RelogAmbiguousIdentifier::RelogAmbiguousIdentifier(
	std::string identifier
) :
	m_identifier(identifier)
// clang-format on
{
	m_type = make_node<RelogMagicType, IRelogType>(m_loc);
}

LIBRELOG_AST_NODE_ADMIT_VISITOR_FUNCTION(RelogParameterIdentifier);

LIBRELOG_AST_NODE_ADMIT_VISITOR_TO_CHILDREN_FUNCTION_HEADER(RelogParameterIdentifier)
{
	m_type->admit(visitor);
}

LIBRELOG_AST_NODE_GET_TYPE_FUNCTION(RelogParameterIdentifier);

LIBRELOG_AST_EXPRESSION_GET_EXPR_TYPE_FUNCTION_HEADER(RelogParameterIdentifier)
{
	return m_type;
}

// clang-format off
RelogParameterIdentifier::RelogParameterIdentifier(
	std::string identifier
) :
	m_identifier(identifier)
// clang-format on
{
	// TODO(Gleb Salmanov): instance-dependent parameter type elaboration
	m_type = make_node<RelogMagicType, IRelogType>(m_loc);
}

LIBRELOG_AST_NODE_ADMIT_VISITOR_FUNCTION(RelogGenvarIdentifier);

LIBRELOG_AST_NODE_ADMIT_VISITOR_TO_CHILDREN_FUNCTION_HEADER(RelogGenvarIdentifier)
{
	m_type->admit(visitor);
}

LIBRELOG_AST_NODE_GET_TYPE_FUNCTION(RelogGenvarIdentifier);

LIBRELOG_AST_EXPRESSION_GET_EXPR_TYPE_FUNCTION_HEADER(RelogGenvarIdentifier)
{
	return m_type;
}

// clang-format off
RelogGenvarIdentifier::RelogGenvarIdentifier(
	std::string identifier
) :
	m_identifier(identifier)
// clang-format on
{
	// TODO(Gleb Salmanov): genvar types??
	m_type = make_node<RelogMagicType, IRelogType>(m_loc);
}

LIBRELOG_AST_NODE_ADMIT_VISITOR_FUNCTION(RelogEntityIdentifier);

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wunused-parameter"
LIBRELOG_AST_NODE_ADMIT_VISITOR_TO_CHILDREN_FUNCTION_HEADER(RelogEntityIdentifier)
{
}
#pragma GCC diagnostic pop

LIBRELOG_AST_NODE_GET_TYPE_FUNCTION(RelogEntityIdentifier);

LIBRELOG_AST_EXPRESSION_GET_EXPR_TYPE_FUNCTION_HEADER(RelogEntityIdentifier)
{
	if(!m_symbol)
		throw std::runtime_error{"Attempted to get type of entity identifier with an unresolved symbol"};

	librelogstd::synced_ptr<IRelogType> type = m_symbol->m_type.lock();

	// type will always be valid when symbol is valid
	assert(type);

	return type;
}

// clang-format off
RelogEntityIdentifier::RelogEntityIdentifier(
	std::string identifier
) :
	m_identifier(identifier)
// clang-format on
{
}

LIBRELOG_AST_NODE_ADMIT_VISITOR_FUNCTION(RelogNumberUnsigned);

LIBRELOG_AST_NODE_ADMIT_VISITOR_TO_CHILDREN_FUNCTION_HEADER(RelogNumberUnsigned)
{
	m_type->admit(visitor);
}

LIBRELOG_AST_NODE_GET_TYPE_FUNCTION(RelogNumberUnsigned);

LIBRELOG_AST_EXPRESSION_GET_EXPR_TYPE_FUNCTION_HEADER(RelogNumberUnsigned)
{
	return m_type;
}

// clang-format off
RelogNumberUnsigned::RelogNumberUnsigned(
	unsigned int number
) :
	m_number(number)
// clang-format on
{
	// TODO(Gleb Salmanov): init type properly
	m_type = make_node<RelogMagicType, IRelogType>(m_loc);
}

LIBRELOG_AST_NODE_ADMIT_VISITOR_FUNCTION(RelogNumberBased);

LIBRELOG_AST_NODE_ADMIT_VISITOR_TO_CHILDREN_FUNCTION_HEADER(RelogNumberBased)
{
	m_type->admit(visitor);
}

LIBRELOG_AST_NODE_GET_TYPE_FUNCTION(RelogNumberBased);

LIBRELOG_AST_EXPRESSION_GET_EXPR_TYPE_FUNCTION_HEADER(RelogNumberBased)
{
	return m_type;
}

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
	// TODO(Gleb Salmanov): init type properly
	m_type = make_node<RelogMagicType, IRelogType>(m_loc);
}

LIBRELOG_AST_NODE_ADMIT_VISITOR_FUNCTION(RelogNumberReal);

LIBRELOG_AST_NODE_ADMIT_VISITOR_TO_CHILDREN_FUNCTION_HEADER(RelogNumberReal)
{
	m_type->admit(visitor);
}

LIBRELOG_AST_NODE_GET_TYPE_FUNCTION(RelogNumberReal);

LIBRELOG_AST_EXPRESSION_GET_EXPR_TYPE_FUNCTION_HEADER(RelogNumberReal)
{
	return m_type;
}

// clang-format off
RelogNumberReal::RelogNumberReal(
	double number
) :
	m_number(number)
// clang-format on
{
	// TODO(Gleb Salmanov): init type properly
	m_type = make_node<RelogMagicType, IRelogType>(m_loc);
}

LIBRELOG_AST_NODE_ADMIT_VISITOR_FUNCTION(RelogString);

LIBRELOG_AST_NODE_ADMIT_VISITOR_TO_CHILDREN_FUNCTION_HEADER(RelogString)
{
	m_type->admit(visitor);
}

LIBRELOG_AST_NODE_GET_TYPE_FUNCTION(RelogString);

LIBRELOG_AST_EXPRESSION_GET_EXPR_TYPE_FUNCTION_HEADER(RelogString)
{
	return m_type;
}

// clang-format off
RelogString::RelogString(
	std::string string
) :
	m_string(string)
// clang-format on
{
	// TODO(Gleb Salmanov): init type properly
	m_type = make_node<RelogMagicType, IRelogType>(m_loc);
}

} // namespace librelog::ast
