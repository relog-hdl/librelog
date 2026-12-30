#pragma once

#include "ast.h"

#include <librelog/scope/scope.h>
#include <librelog/symbol/symbol.h>

#include <librelog/location_reference.hpp>

#include <librelog/constants.h>

#include <librelogstd/synced_ptr.hpp>

#include <memory>
#include <optional>
#include <vector>

// clang-format off
#define USING_LIBRELOG_AST_UTILS \
	using librelog::ast::make_node; \
	using librelog::ast::as_node;

#define LIBRELOG_AST_VISITOR_VISIT_BOILERPLATE \
public: \
	void visit(librelog::ast::RelogModuleDeclaration& node) override; \
	\
	void visit(librelog::ast::RelogModuleDefinition& node) override; \
	\
	void visit(librelog::ast::RelogModuleParameterDeclaration& node) override; \
	\
	void visit(librelog::ast::RelogModuleConnectionDeclaration& node) override; \
	\
	void visit(librelog::ast::RelogModuleConnectionDeclarationAssignment& node) override; \
	\
	void visit(librelog::ast::RelogStatementList& node) override; \
	\
	void visit(librelog::ast::RelogTopLevelStatementList& node) override; \
	\
	void visit(librelog::ast::RelogIfConditional& node) override; \
	\
	void visit(librelog::ast::RelogSwitchConditional& node) override; \
	\
	void visit(librelog::ast::RelogSwitchCase& node) override; \
	\
	void visit(librelog::ast::RelogWhileLoop& node) override; \
	\
	void visit(librelog::ast::RelogForLoop& node) override; \
	\
	void visit(librelog::ast::RelogAtEvent& node) override; \
	\
	void visit(librelog::ast::RelogAtEvery& node) override; \
	\
	void visit(librelog::ast::RelogAtEventSpecifierSignal& node) override; \
	\
	void visit(librelog::ast::RelogAtEventSpecifierSignalEdge& node) override; \
	\
	void visit(librelog::ast::RelogAtEventSpecifierInit& node) override; \
	\
	void visit(librelog::ast::RelogAtEventSpecifierAuto& node) override; \
	\
	void visit(librelog::ast::RelogRepeat& node) override; \
	\
	void visit(librelog::ast::RelogGenerate& node) override; \
	\
	void visit(librelog::ast::RelogModuleInstantiation& node) override; \
	\
	void visit(librelog::ast::RelogModuleParameterNamed& node) override; \
	\
	void visit(librelog::ast::RelogModuleConnectionNamed& node) override; \
	\
	void visit(librelog::ast::RelogDelayStatement& node) override; \
	\
	void visit(librelog::ast::RelogDeclarationList& node) override; \
	\
	void visit(librelog::ast::RelogAssignment& node) override; \
	\
	void visit(librelog::ast::RelogLoopAssignment& node) override; \
	\
	void visit(librelog::ast::RelogDeclarationAssignment& node) override; \
	\
	void visit(librelog::ast::RelogBitSelect& node) override; \
	\
	void visit(librelog::ast::RelogPartSelect& node) override; \
	\
	void visit(librelog::ast::RelogConcatenation& node) override; \
	\
	void visit(librelog::ast::RelogReplication& node) override; \
	\
	void visit(librelog::ast::RelogModifiedValue& node) override; \
	\
	void visit(librelog::ast::RelogValueModifierDelay& node) override; \
	\
	void visit(librelog::ast::RelogValueModifierRepeated& node) override; \
	\
	void visit(librelog::ast::RelogValueModifierAtEventSpecifierList& node) override; \
	\
	void visit(librelog::ast::RelogUnaryOperator& node) override; \
	\
	void visit(librelog::ast::RelogBinaryOperator& node) override; \
	\
	void visit(librelog::ast::RelogTernaryConditional& node) override; \
	\
	void visit(librelog::ast::RelogMagicType& node) override; \
	\
	void visit(librelog::ast::RelogDirectionalType& node) override; \
	\
	void visit(librelog::ast::RelogRangedType& node) override; \
	\
	void visit(librelog::ast::RelogNetType& node) override; \
	\
	void visit(librelog::ast::RelogVariableType& node) override; \
	\
	void visit(librelog::ast::RelogNamedType& node) override; \
	\
	void visit(librelog::ast::RelogAmbiguousIdentifier& node) override; \
	\
	void visit(librelog::ast::RelogParameterIdentifier& node) override; \
	\
	void visit(librelog::ast::RelogGenvarIdentifier& node) override; \
	\
	void visit(librelog::ast::RelogEntityIdentifier& node) override; \
	\
	void visit(librelog::ast::RelogNumberUnsigned& node) override; \
	\
	void visit(librelog::ast::RelogNumberBased& node) override; \
	\
	void visit(librelog::ast::RelogNumberReal& node) override; \
	\
	void visit(librelog::ast::RelogString& node) override;

#define LIBRELOG_AST_NODE_MAKE_NODE_FRIEND_BOILERPLATE \
	template<typename NodeType, typename PtrNodeType, typename... Args> \
	friend librelogstd::synced_ptr<PtrNodeType> make_node(LocationReference loc, Args&&... args); \
	\
	template<typename NodeType, typename PtrNodeType, typename... Args> \
	friend librelogstd::synced_ptr<PtrNodeType> replace_node(librelogstd::synced_ptr<PtrNodeType> node_ptr, Args&&... args);

#define LIBRELOG_AST_NODE_ADMIT_BOILERPLATE \
public: \
	void admit(librelog::ast::IRelogNodeVisitor& visitor) override; \
	\
	void admitToChildren(librelog::ast::IRelogNodeVisitor& visitor) override;

#define LIBRELOG_AST_NODE_GET_TYPE_BOILERPLATE \
public: \
	librelog::ast::RelogNodeType getType() const override;

#define LIBRELOG_AST_EXPRESSION_GET_EXPR_TYPE_BOILERPLATE \
public: \
	librelogstd::synced_ptr<librelog::ast::IRelogType> getExprType() override;

#define LIBRELOG_AST_NODE_ADMIT_VISITOR_FUNCTION(TYPE) \
void \
librelog::ast::TYPE::admit(librelog::ast::IRelogNodeVisitor& visitor) \
{ \
	visitor.visit(*this); \
}

#define LIBRELOG_AST_NODE_ADMIT_VISITOR_TO_CHILDREN_FUNCTION_HEADER(TYPE) \
void \
librelog::ast::TYPE::admitToChildren(librelog::ast::IRelogNodeVisitor& visitor)

#define LIBRELOG_AST_NODE_GET_TYPE_FUNCTION(TYPE) \
librelog::ast::RelogNodeType \
librelog::ast::TYPE::getType() const \
{ \
	return librelog::ast::RelogNodeType::Type_##TYPE; \
}

#define LIBRELOG_AST_EXPRESSION_GET_EXPR_TYPE_FUNCTION_HEADER(TYPE) \
librelogstd::synced_ptr<IRelogType> \
librelog::ast::TYPE::getExprType()
// clang-format on

namespace librelog::ast
{

template<typename NodeType, typename PtrNodeType = IRelogNode, typename... Args>
librelogstd::synced_ptr<PtrNodeType>
make_node(LocationReference loc, Args&&... args);

struct IRelogNode
{
	public:
		librelogstd::weak_synced_ptr<IRelogNode> m_parent_ptr;
		librelogstd::weak_synced_ptr<IRelogNode> m_self_ptr;

	public:
		LocationReference m_loc;

	protected:
		librelogstd::synced_ptr<librelog::scope::RelogScope> m_scope;
		librelogstd::synced_ptr<librelog::symbol::RelogSymbolTable> m_symbol_table;
		// invariant: m_symbol_table must point to symbol table of m_scope

	public:
		virtual ~IRelogNode() = default;

		virtual void admit(IRelogNodeVisitor& visitor) = 0;

		virtual void admitToChildren(IRelogNodeVisitor& visitor) = 0;

		virtual RelogNodeType getType() const;

	public:
		inline librelogstd::synced_ptr<librelog::scope::RelogScope> getScope();

		inline librelogstd::synced_ptr<librelog::symbol::RelogSymbolTable> getSymbolTable();

		void setScope(librelogstd::synced_ptr<librelog::scope::RelogScope> scope);

	protected:
		IRelogNode() = default;
		// root node type, do not construct
};

struct IRelogNodeVisitor
{
	public:
		virtual ~IRelogNodeVisitor() = default;

		virtual void visit(RelogModuleDeclaration& node) = 0;

		virtual void visit(RelogModuleDefinition& node) = 0;

		virtual void visit(RelogModuleParameterDeclaration& node) = 0;

		virtual void visit(RelogModuleConnectionDeclaration& node) = 0;

		virtual void visit(RelogModuleConnectionDeclarationAssignment& node) = 0;

		virtual void visit(RelogStatementList& node) = 0;

		virtual void visit(RelogTopLevelStatementList& node) = 0;

		virtual void visit(RelogIfConditional& node) = 0;

		virtual void visit(RelogSwitchConditional& node) = 0;

		virtual void visit(RelogSwitchCase& node) = 0;

		virtual void visit(RelogWhileLoop& node) = 0;

		virtual void visit(RelogForLoop& node) = 0;

		virtual void visit(RelogAtEvent& node) = 0;

		virtual void visit(RelogAtEvery& node) = 0;

		virtual void visit(RelogAtEventSpecifierSignal& node) = 0;

		virtual void visit(RelogAtEventSpecifierSignalEdge& node) = 0;

		virtual void visit(RelogAtEventSpecifierInit& node) = 0;

		virtual void visit(RelogAtEventSpecifierAuto& node) = 0;

		virtual void visit(RelogRepeat& node) = 0;

		virtual void visit(RelogGenerate& node) = 0;

		virtual void visit(RelogModuleInstantiation& node) = 0;

		virtual void visit(RelogModuleParameterNamed& node) = 0;

		virtual void visit(RelogModuleConnectionNamed& node) = 0;

		virtual void visit(RelogDelayStatement& node) = 0;

		virtual void visit(RelogDeclarationList& node) = 0;

		virtual void visit(RelogAssignment& node) = 0;

		virtual void visit(RelogLoopAssignment& node) = 0;

		virtual void visit(RelogDeclarationAssignment& node) = 0;

		virtual void visit(RelogBitSelect& node) = 0;

		virtual void visit(RelogPartSelect& node) = 0;

		virtual void visit(RelogConcatenation& node) = 0;

		virtual void visit(RelogReplication& node) = 0;

		virtual void visit(RelogModifiedValue& node) = 0;

		virtual void visit(RelogValueModifierDelay& node) = 0;

		virtual void visit(RelogValueModifierRepeated& node) = 0;

		virtual void visit(RelogValueModifierAtEventSpecifierList& node) = 0;

		virtual void visit(RelogUnaryOperator& node) = 0;

		virtual void visit(RelogBinaryOperator& node) = 0;

		virtual void visit(RelogTernaryConditional& node) = 0;

		virtual void visit(RelogMagicType& node) = 0;

		virtual void visit(RelogDirectionalType& node) = 0;

		virtual void visit(RelogRangedType& node) = 0;

		virtual void visit(RelogNetType& node) = 0;

		virtual void visit(RelogVariableType& node) = 0;

		virtual void visit(RelogNamedType& node) = 0;

		virtual void visit(RelogAmbiguousIdentifier& node) = 0;

		virtual void visit(RelogParameterIdentifier& node) = 0;

		virtual void visit(RelogGenvarIdentifier& node) = 0;

		virtual void visit(RelogEntityIdentifier& node) = 0;

		virtual void visit(RelogNumberUnsigned& node) = 0;

		virtual void visit(RelogNumberBased& node) = 0;

		virtual void visit(RelogNumberReal& node) = 0;

		virtual void visit(RelogString& node) = 0;
};

struct IRelogStatement : public IRelogNode
{
		LIBRELOG_AST_NODE_GET_TYPE_BOILERPLATE;

	public:
		virtual ~IRelogStatement() = default;

	protected:
		IRelogStatement() = default;
		// category node, do not construct
};

struct IRelogExpression : public IRelogNode
{
		LIBRELOG_AST_NODE_GET_TYPE_BOILERPLATE;

	public:
		virtual ~IRelogExpression() = default;

		virtual librelogstd::synced_ptr<IRelogType> getExprType() = 0;

	protected:
		IRelogExpression() = default;
		// category node, do not construct
};

struct RelogModuleDeclaration final : public IRelogStatement
{
		LIBRELOG_AST_NODE_ADMIT_BOILERPLATE;
		LIBRELOG_AST_NODE_GET_TYPE_BOILERPLATE;
		LIBRELOG_AST_NODE_MAKE_NODE_FRIEND_BOILERPLATE;

	public:
		librelogstd::synced_ptr<RelogNamedType> m_decl_type;
		std::vector<librelogstd::synced_ptr<RelogModuleParameterDeclaration>> m_parameters;
		std::vector<librelogstd::synced_ptr<RelogModuleConnectionDeclaration>> m_connections;

	public:
		librelogstd::synced_ptr<librelog::scope::RelogScope> m_argument_scope;

	protected:
		// clang-format off
		RelogModuleDeclaration(
			librelogstd::synced_ptr<RelogNamedType> decl_type,
			std::vector<librelogstd::synced_ptr<RelogModuleParameterDeclaration>> parameters,
			std::vector<librelogstd::synced_ptr<RelogModuleConnectionDeclaration>> connections
		);
		// clang-format on
};

struct RelogModuleDefinition final : public IRelogStatement
{
		LIBRELOG_AST_NODE_ADMIT_BOILERPLATE;
		LIBRELOG_AST_NODE_GET_TYPE_BOILERPLATE;
		LIBRELOG_AST_NODE_MAKE_NODE_FRIEND_BOILERPLATE;

	public:
		librelogstd::synced_ptr<RelogNamedType> m_defn_type;
		std::vector<librelogstd::synced_ptr<RelogModuleParameterDeclaration>> m_parameters;
		std::vector<librelogstd::synced_ptr<RelogModuleConnectionDeclaration>> m_connections;
		librelogstd::synced_ptr<RelogStatementList> m_body;

	public:
		librelogstd::synced_ptr<librelog::scope::RelogScope> m_argument_scope;

	protected:
		// clang-format off
		RelogModuleDefinition(
			librelogstd::synced_ptr<RelogNamedType> defn_type,
			std::vector<librelogstd::synced_ptr<RelogModuleParameterDeclaration>> parameters,
			std::vector<librelogstd::synced_ptr<RelogModuleConnectionDeclaration>> connections,
			librelogstd::synced_ptr<RelogStatementList> body
		);
		// clang-format on
};

struct RelogModuleParameterDeclaration final : public IRelogNode
{
		LIBRELOG_AST_NODE_ADMIT_BOILERPLATE;
		LIBRELOG_AST_NODE_GET_TYPE_BOILERPLATE;
		LIBRELOG_AST_NODE_MAKE_NODE_FRIEND_BOILERPLATE;

	public:
		librelogstd::synced_ptr<RelogParameterIdentifier> m_identifier;
		librelogstd::synced_ptr<IRelogExpression> m_default_expr;

	protected:
		// clang-format off
		RelogModuleParameterDeclaration(
			librelogstd::synced_ptr<RelogParameterIdentifier> identifier,
			librelogstd::synced_ptr<IRelogExpression> default_expr
		);
		// clang-format on
};

struct RelogModuleConnectionDeclaration : public IRelogNode
{
		LIBRELOG_AST_NODE_ADMIT_BOILERPLATE;
		LIBRELOG_AST_NODE_GET_TYPE_BOILERPLATE;
		LIBRELOG_AST_NODE_MAKE_NODE_FRIEND_BOILERPLATE;

	public:
		virtual ~RelogModuleConnectionDeclaration() = default;

	public:
		librelogstd::synced_ptr<IRelogType> m_type;
		librelogstd::synced_ptr<RelogEntityIdentifier> m_identifier;

	protected:
		// clang-format off
		RelogModuleConnectionDeclaration(
			librelogstd::synced_ptr<IRelogType> type,
			librelogstd::synced_ptr<RelogEntityIdentifier> identifier
		);
		// clang-format on
};

struct RelogModuleConnectionDeclarationAssignment final : public RelogModuleConnectionDeclaration
{
		LIBRELOG_AST_NODE_ADMIT_BOILERPLATE;
		LIBRELOG_AST_NODE_GET_TYPE_BOILERPLATE;
		LIBRELOG_AST_NODE_MAKE_NODE_FRIEND_BOILERPLATE;

	public:
		enum AssignmentType
		{
			CONTINOUS = RELOG_ASSIGNMENT_TYPE_START,
			BLOCKING,
			NON_BLOCKING
		};

	public:
		AssignmentType m_assignment_type;
		librelogstd::synced_ptr<IRelogExpression> m_expr;

	protected:
		// clang-format off
		RelogModuleConnectionDeclarationAssignment(
			librelogstd::synced_ptr<IRelogType> type,
			librelogstd::synced_ptr<RelogEntityIdentifier> identifier,
			AssignmentType assignment_type,
			librelogstd::synced_ptr<IRelogExpression> expr
		);
		// clang-format on
};

struct RelogStatementList : public IRelogStatement
{
		LIBRELOG_AST_NODE_ADMIT_BOILERPLATE;
		LIBRELOG_AST_NODE_GET_TYPE_BOILERPLATE;
		LIBRELOG_AST_NODE_MAKE_NODE_FRIEND_BOILERPLATE;

	public:
		virtual ~RelogStatementList() = default;

	public:
		std::vector<librelogstd::synced_ptr<IRelogStatement>> m_statements;

	protected:
		RelogStatementList() = default;
};

struct RelogTopLevelStatementList final : public RelogStatementList
{
		LIBRELOG_AST_NODE_ADMIT_BOILERPLATE;
		LIBRELOG_AST_NODE_GET_TYPE_BOILERPLATE;
		LIBRELOG_AST_NODE_MAKE_NODE_FRIEND_BOILERPLATE;

	protected:
		RelogTopLevelStatementList() = default;
};

struct RelogIfConditional final : public IRelogStatement
{
		LIBRELOG_AST_NODE_ADMIT_BOILERPLATE;
		LIBRELOG_AST_NODE_GET_TYPE_BOILERPLATE;
		LIBRELOG_AST_NODE_MAKE_NODE_FRIEND_BOILERPLATE;

	public:
		librelogstd::synced_ptr<IRelogExpression> m_condition;
		librelogstd::synced_ptr<RelogStatementList> m_if_body;
		librelogstd::synced_ptr<RelogStatementList> m_else_body;

	protected:
		// clang-format off
		RelogIfConditional(
			librelogstd::synced_ptr<IRelogExpression> condition
		);
		// clang-format on
};

struct RelogSwitchConditional final : public IRelogStatement
{
		LIBRELOG_AST_NODE_ADMIT_BOILERPLATE;
		LIBRELOG_AST_NODE_GET_TYPE_BOILERPLATE;
		LIBRELOG_AST_NODE_MAKE_NODE_FRIEND_BOILERPLATE;

	public:
		enum SwitchType
		{
			SWITCH,
			ZSWITCH,
			XSWITCH
		};

	public:
		SwitchType m_switch_type;
		librelogstd::synced_ptr<IRelogExpression> m_switch_expr;
		std::vector<librelogstd::synced_ptr<RelogSwitchCase>> m_cases;

	protected:
		// clang-format off
		RelogSwitchConditional(
			SwitchType switch_type,
			librelogstd::synced_ptr<IRelogExpression> switch_expr
		);
		// clang-format on
};

struct RelogSwitchCase final : public IRelogNode
{
		LIBRELOG_AST_NODE_ADMIT_BOILERPLATE;
		LIBRELOG_AST_NODE_GET_TYPE_BOILERPLATE;
		LIBRELOG_AST_NODE_MAKE_NODE_FRIEND_BOILERPLATE;

	public:
		std::vector<librelogstd::synced_ptr<IRelogExpression>> m_conditions;
		librelogstd::synced_ptr<RelogStatementList> m_body;

	protected:
		// clang-format off
		RelogSwitchCase(
			std::vector<librelogstd::synced_ptr<IRelogExpression>> conditions
		);

		RelogSwitchCase();
		// clang-format on
};

struct RelogWhileLoop final : public IRelogStatement
{
		LIBRELOG_AST_NODE_ADMIT_BOILERPLATE;
		LIBRELOG_AST_NODE_GET_TYPE_BOILERPLATE;
		LIBRELOG_AST_NODE_MAKE_NODE_FRIEND_BOILERPLATE;

	public:
		bool m_is_do_while = false;
		librelogstd::synced_ptr<IRelogExpression> m_condition;
		librelogstd::synced_ptr<RelogStatementList> m_body;

	protected:
		// clang-format off
		RelogWhileLoop(
			librelogstd::synced_ptr<IRelogExpression> condition
		);
		// clang-format on
};

struct RelogForLoop final : public IRelogStatement
{
		LIBRELOG_AST_NODE_ADMIT_BOILERPLATE;
		LIBRELOG_AST_NODE_GET_TYPE_BOILERPLATE;
		LIBRELOG_AST_NODE_MAKE_NODE_FRIEND_BOILERPLATE;

	public:
		librelogstd::synced_ptr<RelogLoopAssignment> m_intial_assingment;
		librelogstd::synced_ptr<IRelogExpression> m_condition;
		librelogstd::synced_ptr<RelogLoopAssignment> m_repeating_assignment;
		librelogstd::synced_ptr<RelogStatementList> m_body;

	protected:
		// clang-format off
		RelogForLoop(
			librelogstd::synced_ptr<RelogLoopAssignment> intial_assingment,
			librelogstd::synced_ptr<IRelogExpression> condition,
			librelogstd::synced_ptr<RelogLoopAssignment> repeating_assignment
		);
		// clang-format on
};

struct RelogAtEvent final : public IRelogStatement
{
		LIBRELOG_AST_NODE_ADMIT_BOILERPLATE;
		LIBRELOG_AST_NODE_GET_TYPE_BOILERPLATE;
		LIBRELOG_AST_NODE_MAKE_NODE_FRIEND_BOILERPLATE;

	public:
		std::vector<librelogstd::synced_ptr<IRelogAtEventSpecifier>> m_events;

	protected:
		// clang-format off
		RelogAtEvent(std::vector<librelogstd::synced_ptr<IRelogAtEventSpecifier>> events);
		// clang-format on
};

struct RelogAtEvery final : public IRelogStatement
{
		LIBRELOG_AST_NODE_ADMIT_BOILERPLATE;
		LIBRELOG_AST_NODE_GET_TYPE_BOILERPLATE;
		LIBRELOG_AST_NODE_MAKE_NODE_FRIEND_BOILERPLATE;

	public:
		std::vector<librelogstd::synced_ptr<IRelogAtEventSpecifier>> m_events;
		librelogstd::synced_ptr<RelogStatementList> m_body;

	protected:
		// clang-format off
		RelogAtEvery(
			std::vector<librelogstd::synced_ptr<IRelogAtEventSpecifier>> events,
			librelogstd::synced_ptr<RelogStatementList> body
		);
		// clang-format on
};

struct IRelogAtEventSpecifier : public IRelogNode
{
		LIBRELOG_AST_NODE_GET_TYPE_BOILERPLATE;

	public:
		virtual ~IRelogAtEventSpecifier() = default;

	protected:
		IRelogAtEventSpecifier() = default;
		// category node, do not construct
};

struct RelogAtEventSpecifierSignal : public IRelogAtEventSpecifier
{
		LIBRELOG_AST_NODE_ADMIT_BOILERPLATE;
		LIBRELOG_AST_NODE_GET_TYPE_BOILERPLATE;
		LIBRELOG_AST_NODE_MAKE_NODE_FRIEND_BOILERPLATE;

	public:
		virtual ~RelogAtEventSpecifierSignal() = default;

	public:
		librelogstd::synced_ptr<IRelogExpression> m_signal;

	protected:
		// clang-format off
		RelogAtEventSpecifierSignal(
			librelogstd::synced_ptr<IRelogExpression> signal
		);
		// clang-format on
};

struct RelogAtEventSpecifierSignalEdge final : public RelogAtEventSpecifierSignal
{
		LIBRELOG_AST_NODE_ADMIT_BOILERPLATE;
		LIBRELOG_AST_NODE_GET_TYPE_BOILERPLATE;
		LIBRELOG_AST_NODE_MAKE_NODE_FRIEND_BOILERPLATE;

	public:
		enum EdgeType
		{
			RISE,
			FALL,
			EDGE_01,
			EDGE_10,
			EDGE_0x,
			EDGE_1x,
			EDGE_x1,
			EDGE_x0,
			EDGE_UNK
		};

	public:
		EdgeType m_edge_type;

	protected:
		// clang-format off
		RelogAtEventSpecifierSignalEdge(
			EdgeType edge_type,
			librelogstd::synced_ptr<IRelogExpression> signal
		);
		// clang-format on
};

struct RelogAtEventSpecifierInit final : public IRelogAtEventSpecifier
{
		LIBRELOG_AST_NODE_ADMIT_BOILERPLATE;
		LIBRELOG_AST_NODE_GET_TYPE_BOILERPLATE;
		LIBRELOG_AST_NODE_MAKE_NODE_FRIEND_BOILERPLATE;

	protected:
		RelogAtEventSpecifierInit() = default;
};

struct RelogAtEventSpecifierAuto final : public IRelogAtEventSpecifier
{
		LIBRELOG_AST_NODE_ADMIT_BOILERPLATE;
		LIBRELOG_AST_NODE_GET_TYPE_BOILERPLATE;
		LIBRELOG_AST_NODE_MAKE_NODE_FRIEND_BOILERPLATE;

	protected:
		RelogAtEventSpecifierAuto() = default;
};

struct RelogRepeat final : public IRelogStatement
{
		LIBRELOG_AST_NODE_ADMIT_BOILERPLATE;
		LIBRELOG_AST_NODE_GET_TYPE_BOILERPLATE;
		LIBRELOG_AST_NODE_MAKE_NODE_FRIEND_BOILERPLATE;

	public:
		librelogstd::synced_ptr<IRelogExpression> m_repeat_expr;
		librelogstd::synced_ptr<RelogStatementList> m_body;

	protected:
		// clang-format off
		RelogRepeat(
			librelogstd::synced_ptr<IRelogExpression> repeat_expr
		);
		// clang-format on
};

struct RelogGenerate final : public IRelogStatement
{
		LIBRELOG_AST_NODE_ADMIT_BOILERPLATE;
		LIBRELOG_AST_NODE_GET_TYPE_BOILERPLATE;
		LIBRELOG_AST_NODE_MAKE_NODE_FRIEND_BOILERPLATE;

	public:
		librelogstd::synced_ptr<RelogGenvarIdentifier> m_genvar;
		librelogstd::synced_ptr<IRelogStatement> m_body;

	protected:
		// clang-format off
		RelogGenerate(
			librelogstd::synced_ptr<RelogGenvarIdentifier> genvar
		);
		// clang-format on
};

struct RelogModuleInstantiation final : public IRelogStatement
{
		LIBRELOG_AST_NODE_ADMIT_BOILERPLATE;
		LIBRELOG_AST_NODE_GET_TYPE_BOILERPLATE;
		LIBRELOG_AST_NODE_MAKE_NODE_FRIEND_BOILERPLATE;

	public:
		librelogstd::synced_ptr<IRelogType> m_module_identifier;
		librelogstd::synced_ptr<RelogEntityIdentifier> m_instance_identifier;
		std::vector<librelogstd::synced_ptr<IRelogNode>> m_parameters;
		std::vector<librelogstd::synced_ptr<IRelogNode>> m_connections;

	protected:
		// clang-format off
		RelogModuleInstantiation(
			librelogstd::synced_ptr<IRelogType> module_identifier,
			librelogstd::synced_ptr<RelogEntityIdentifier> instance_identifier,
			std::vector<librelogstd::synced_ptr<IRelogNode>> parameters,
			std::vector<librelogstd::synced_ptr<IRelogNode>> connections
		);
		// clang-format on
};

struct RelogModuleParameterNamed final : public IRelogNode
{
		LIBRELOG_AST_NODE_ADMIT_BOILERPLATE;
		LIBRELOG_AST_NODE_GET_TYPE_BOILERPLATE;
		LIBRELOG_AST_NODE_MAKE_NODE_FRIEND_BOILERPLATE;

	public:
		librelogstd::synced_ptr<RelogParameterIdentifier> m_identifier;
		librelogstd::synced_ptr<IRelogExpression> m_expr;

	protected:
		// clang-format off
		RelogModuleParameterNamed(
			librelogstd::synced_ptr<RelogParameterIdentifier> identifier,
			librelogstd::synced_ptr<IRelogExpression> expr
		);
		// clang-format on
};

struct RelogModuleConnectionNamed final : public IRelogNode
{
		LIBRELOG_AST_NODE_ADMIT_BOILERPLATE;
		LIBRELOG_AST_NODE_GET_TYPE_BOILERPLATE;
		LIBRELOG_AST_NODE_MAKE_NODE_FRIEND_BOILERPLATE;

	public:
		librelogstd::synced_ptr<RelogEntityIdentifier> m_identifier;
		librelogstd::synced_ptr<IRelogExpression> m_expr;

	protected:
		// clang-format off
		RelogModuleConnectionNamed(
			librelogstd::synced_ptr<RelogEntityIdentifier> identifier,
			librelogstd::synced_ptr<IRelogExpression> expr
		);
		// clang-format on
};

struct RelogDelayStatement final : public IRelogStatement
{
		LIBRELOG_AST_NODE_ADMIT_BOILERPLATE;
		LIBRELOG_AST_NODE_GET_TYPE_BOILERPLATE;
		LIBRELOG_AST_NODE_MAKE_NODE_FRIEND_BOILERPLATE;

	public:
		librelogstd::synced_ptr<IRelogExpression> m_delay;
		librelogstd::synced_ptr<RelogStatementList> m_body;

	protected:
		// clang-format off
		RelogDelayStatement(
			librelogstd::synced_ptr<IRelogExpression> delay,
			librelogstd::synced_ptr<RelogStatementList> body
		);
		// clang-format on
};

struct RelogDeclarationList final : public IRelogStatement
{
		LIBRELOG_AST_NODE_ADMIT_BOILERPLATE;
		LIBRELOG_AST_NODE_GET_TYPE_BOILERPLATE;
		LIBRELOG_AST_NODE_MAKE_NODE_FRIEND_BOILERPLATE;

	public:
		librelogstd::synced_ptr<IRelogType> m_type;
		std::vector<librelogstd::synced_ptr<IRelogNode>> m_declarations;

	protected:
		// clang-format off
		RelogDeclarationList(
			librelogstd::synced_ptr<IRelogType> type,
			std::vector<librelogstd::synced_ptr<IRelogNode>> declarations
		);
		// clang-format on
};

struct RelogAssignment final : public IRelogStatement
{
		LIBRELOG_AST_NODE_ADMIT_BOILERPLATE;
		LIBRELOG_AST_NODE_GET_TYPE_BOILERPLATE;
		LIBRELOG_AST_NODE_MAKE_NODE_FRIEND_BOILERPLATE;

	public:
		enum AssignmentType
		{
			CONTINOUS = RELOG_ASSIGNMENT_TYPE_START,
			BLOCKING,
			NON_BLOCKING
		};

	public:
		AssignmentType m_assignment_type;
		librelogstd::synced_ptr<IRelogExpression> m_lvalue;
		librelogstd::synced_ptr<IRelogExpression> m_expr;

	protected:
		// clang-format off
		RelogAssignment(
			AssignmentType assignment_type,
			librelogstd::synced_ptr<IRelogExpression> lvalue,
			librelogstd::synced_ptr<IRelogExpression> expr
		);
		// clang-format on
};

struct RelogLoopAssignment final : public IRelogNode
{
		LIBRELOG_AST_NODE_ADMIT_BOILERPLATE;
		LIBRELOG_AST_NODE_GET_TYPE_BOILERPLATE;
		LIBRELOG_AST_NODE_MAKE_NODE_FRIEND_BOILERPLATE;

	public:
		librelogstd::synced_ptr<IRelogExpression> m_lvalue;
		librelogstd::synced_ptr<IRelogExpression> m_expr;

	protected:
		// clang-format off
		RelogLoopAssignment(
			librelogstd::synced_ptr<IRelogExpression> lvalue,
			librelogstd::synced_ptr<IRelogExpression> expr
		);
		// clang-format on
};

struct RelogDeclarationAssignment final : public IRelogNode
{
		LIBRELOG_AST_NODE_ADMIT_BOILERPLATE;
		LIBRELOG_AST_NODE_GET_TYPE_BOILERPLATE;
		LIBRELOG_AST_NODE_MAKE_NODE_FRIEND_BOILERPLATE;

	public:
		enum AssignmentType
		{
			CONTINOUS = RELOG_ASSIGNMENT_TYPE_START,
			BLOCKING,
			NON_BLOCKING
		};

	public:
		AssignmentType m_assignment_type;
		librelogstd::synced_ptr<IRelogExpression> m_lvalue;
		librelogstd::synced_ptr<IRelogExpression> m_expr;

	protected:
		// clang-format off
		RelogDeclarationAssignment(
			AssignmentType assignment_type,
			librelogstd::synced_ptr<IRelogExpression> lvalue,
			librelogstd::synced_ptr<IRelogExpression> expr
		);
		// clang-format on
};

struct IRelogSelect : public IRelogExpression
{
		LIBRELOG_AST_NODE_GET_TYPE_BOILERPLATE;

	public:
		virtual ~IRelogSelect() = default;

	public:
		librelogstd::synced_ptr<IRelogExpression> m_target;

	protected:
		// clang-format off
		IRelogSelect(
			librelogstd::synced_ptr<IRelogExpression> target
		);
		// clang-format on
		// category node, do not construct
};

struct RelogBitSelect final : public IRelogSelect
{
		LIBRELOG_AST_NODE_ADMIT_BOILERPLATE;
		LIBRELOG_AST_NODE_GET_TYPE_BOILERPLATE;
		LIBRELOG_AST_NODE_MAKE_NODE_FRIEND_BOILERPLATE;
		LIBRELOG_AST_EXPRESSION_GET_EXPR_TYPE_BOILERPLATE;

	public:
		librelogstd::synced_ptr<IRelogExpression> m_expr;

		librelogstd::synced_ptr<IRelogType> m_type;

	protected:
		// clang-format off
		RelogBitSelect(
			librelogstd::synced_ptr<IRelogExpression> target,
			librelogstd::synced_ptr<IRelogExpression> expr
		);
		// clang-format on
};

struct RelogPartSelect final : public IRelogSelect
{
		LIBRELOG_AST_NODE_ADMIT_BOILERPLATE;
		LIBRELOG_AST_NODE_GET_TYPE_BOILERPLATE;
		LIBRELOG_AST_NODE_MAKE_NODE_FRIEND_BOILERPLATE;
		LIBRELOG_AST_EXPRESSION_GET_EXPR_TYPE_BOILERPLATE;

	public:
		enum PartSelectType
		{
			BASE_ASCENDING,
			BASE_DESCENDING,
			CONSTANT
		};

	public:
		PartSelectType m_part_select_type;
		librelogstd::synced_ptr<IRelogExpression> m_start;
		librelogstd::synced_ptr<IRelogExpression> m_end;

		librelogstd::synced_ptr<IRelogType> m_type;

	protected:
		// clang-format off
		RelogPartSelect(
			librelogstd::synced_ptr<IRelogExpression> target,
			PartSelectType part_select_type,
			librelogstd::synced_ptr<IRelogExpression> start,
			librelogstd::synced_ptr<IRelogExpression> end
		);
		// clang-format on
};

struct RelogConcatenation : public IRelogExpression
{
		LIBRELOG_AST_NODE_ADMIT_BOILERPLATE;
		LIBRELOG_AST_NODE_GET_TYPE_BOILERPLATE;
		LIBRELOG_AST_NODE_MAKE_NODE_FRIEND_BOILERPLATE;
		LIBRELOG_AST_EXPRESSION_GET_EXPR_TYPE_BOILERPLATE;

	public:
		virtual ~RelogConcatenation() = default;

	public:
		std::vector<librelogstd::synced_ptr<IRelogExpression>> m_targets;

		librelogstd::synced_ptr<IRelogType> m_type;

	protected:
		// clang-format off
		RelogConcatenation(
			std::vector<librelogstd::synced_ptr<IRelogExpression>> targets
		);
		// clang-format on
};

struct RelogReplication final : public RelogConcatenation
{
		LIBRELOG_AST_NODE_ADMIT_BOILERPLATE;
		LIBRELOG_AST_NODE_GET_TYPE_BOILERPLATE;
		LIBRELOG_AST_NODE_MAKE_NODE_FRIEND_BOILERPLATE;
		LIBRELOG_AST_EXPRESSION_GET_EXPR_TYPE_BOILERPLATE;

	public:
		librelogstd::synced_ptr<IRelogExpression> m_replication_expr;

	protected:
		// clang-format off
		RelogReplication(
			librelogstd::synced_ptr<IRelogExpression> replication_expr,
			std::vector<librelogstd::synced_ptr<IRelogExpression>> targets
		);
		// clang-format on
};

struct RelogModifiedValue : public IRelogExpression
{
		LIBRELOG_AST_NODE_ADMIT_BOILERPLATE;
		LIBRELOG_AST_NODE_GET_TYPE_BOILERPLATE;
		LIBRELOG_AST_NODE_MAKE_NODE_FRIEND_BOILERPLATE;
		LIBRELOG_AST_EXPRESSION_GET_EXPR_TYPE_BOILERPLATE;

	public:
		librelogstd::synced_ptr<IRelogValueModifier> m_modifier;
		librelogstd::synced_ptr<IRelogExpression> m_value;

		librelogstd::synced_ptr<IRelogType> m_type;

	protected:
		// clang-format off
		RelogModifiedValue(
			librelogstd::synced_ptr<IRelogValueModifier> modifier,
			librelogstd::synced_ptr<IRelogExpression> value
		);
		// clang-format on
};

struct IRelogValueModifier : public IRelogNode
{
		LIBRELOG_AST_NODE_GET_TYPE_BOILERPLATE;

	public:
		virtual ~IRelogValueModifier() = default;

	protected:
		IRelogValueModifier() = default;
		// category node, do not construct
};

struct RelogValueModifierDelay final : public IRelogValueModifier
{
		LIBRELOG_AST_NODE_ADMIT_BOILERPLATE;
		LIBRELOG_AST_NODE_GET_TYPE_BOILERPLATE;
		LIBRELOG_AST_NODE_MAKE_NODE_FRIEND_BOILERPLATE;

	public:
		librelogstd::synced_ptr<IRelogExpression> m_delay;

	protected:
		// clang-format off
		RelogValueModifierDelay(
			librelogstd::synced_ptr<IRelogExpression> delay
		);
		// clang-format on
};

struct RelogValueModifierRepeated final : public IRelogValueModifier
{
		LIBRELOG_AST_NODE_ADMIT_BOILERPLATE;
		LIBRELOG_AST_NODE_GET_TYPE_BOILERPLATE;
		LIBRELOG_AST_NODE_MAKE_NODE_FRIEND_BOILERPLATE;

	public:
		librelogstd::synced_ptr<IRelogExpression> m_repeat_expr;
		librelogstd::synced_ptr<IRelogValueModifier> m_modifier;

	protected:
		// clang-format off
		RelogValueModifierRepeated(
			librelogstd::synced_ptr<IRelogExpression> repeat_expr,
			librelogstd::synced_ptr<IRelogValueModifier> modifier
		);
		// clang-format on
};

struct RelogValueModifierAtEventSpecifierList final : public IRelogValueModifier
{
		LIBRELOG_AST_NODE_ADMIT_BOILERPLATE;
		LIBRELOG_AST_NODE_GET_TYPE_BOILERPLATE;
		LIBRELOG_AST_NODE_MAKE_NODE_FRIEND_BOILERPLATE;

	public:
		std::vector<librelogstd::synced_ptr<IRelogAtEventSpecifier>> m_events;

	protected:
		// clang-format off
		RelogValueModifierAtEventSpecifierList(
			std::vector<librelogstd::synced_ptr<IRelogAtEventSpecifier>> events
		);
		// clang-format on
};

struct RelogUnaryOperator final : public IRelogExpression
{
		LIBRELOG_AST_NODE_ADMIT_BOILERPLATE;
		LIBRELOG_AST_NODE_GET_TYPE_BOILERPLATE;
		LIBRELOG_AST_NODE_MAKE_NODE_FRIEND_BOILERPLATE;
		LIBRELOG_AST_EXPRESSION_GET_EXPR_TYPE_BOILERPLATE;

	public:
		enum OperatorType
		{
			PLUS = RELOG_OP_TYPE_START_UNARY,
			MINUS,
			LOGICAL_NEGATION,
			BITWISE_NEGATION,
			REDUCTION_AND,
			REDUCTION_NAND,
			REDUCTION_OR,
			REDUCTION_NOR,
			REDUCTION_XOR,
			REDUCTION_XNOR
		};

	public:
		OperatorType m_op_type;
		librelogstd::synced_ptr<IRelogExpression> m_operand;

		librelogstd::synced_ptr<IRelogType> m_type;

	protected:
		// clang-format off
		RelogUnaryOperator(
			OperatorType op_type,
			librelogstd::synced_ptr<IRelogExpression> operand
		);
		// clang-format on
};

struct RelogBinaryOperator final : public IRelogExpression
{
		LIBRELOG_AST_NODE_ADMIT_BOILERPLATE;
		LIBRELOG_AST_NODE_GET_TYPE_BOILERPLATE;
		LIBRELOG_AST_NODE_MAKE_NODE_FRIEND_BOILERPLATE;
		LIBRELOG_AST_EXPRESSION_GET_EXPR_TYPE_BOILERPLATE;

	public:
		enum OperatorType
		{
			PLUS = RELOG_OP_TYPE_START_BINARY,
			MINUS,
			MULTIPLY,
			DIVIDE,
			MODULUS,
			EQUALS,
			NOT_EQUALS,
			LOGICAL_AND,
			LOGICAL_OR,
			LESS_THAN,
			LESS_THAN_OR_EQ,
			GREATER_THAN,
			GREATER_THAN_OR_EQ,
			BITWISE_AND,
			BITWISE_OR,
			BITWISE_XOR,
			BITWISE_XNOR,
			LOGICAL_SHIFT_RIGHT,
			LOGICAL_SHIFT_LEFT,
			ARITHMETIC_SHIFT_RIGHT,
			ARITHMETIC_SHIFT_LEFT
		};

	public:
		OperatorType m_op_type;
		librelogstd::synced_ptr<IRelogExpression> m_operand1;
		librelogstd::synced_ptr<IRelogExpression> m_operand2;

		librelogstd::synced_ptr<IRelogType> m_type;

	protected:
		// clang-format off
		RelogBinaryOperator(
			OperatorType op_type,
			librelogstd::synced_ptr<IRelogExpression> operand1,
			librelogstd::synced_ptr<IRelogExpression> operand2
		);
		// clang-format on
};

struct RelogTernaryConditional final : public IRelogExpression
{
		LIBRELOG_AST_NODE_ADMIT_BOILERPLATE;
		LIBRELOG_AST_NODE_GET_TYPE_BOILERPLATE;
		LIBRELOG_AST_NODE_MAKE_NODE_FRIEND_BOILERPLATE;
		LIBRELOG_AST_EXPRESSION_GET_EXPR_TYPE_BOILERPLATE;

	public:
		librelogstd::synced_ptr<IRelogExpression> m_condition;
		librelogstd::synced_ptr<IRelogExpression> m_if_expr;
		librelogstd::synced_ptr<IRelogExpression> m_else_expr;

		librelogstd::synced_ptr<IRelogType> m_type;

	protected:
		// clang-format off
		RelogTernaryConditional(
			librelogstd::synced_ptr<IRelogExpression> condition,
			librelogstd::synced_ptr<IRelogExpression> if_expr,
			librelogstd::synced_ptr<IRelogExpression> else_expr
		);
		// clang-format on
};

struct IRelogType : public IRelogNode
{
		LIBRELOG_AST_NODE_GET_TYPE_BOILERPLATE;

	public:
		virtual ~IRelogType() = default;

	protected:
		IRelogType() = default;
		// category node, do not construct
};

struct RelogMagicType final : public IRelogType
{
		LIBRELOG_AST_NODE_ADMIT_BOILERPLATE;
		LIBRELOG_AST_NODE_GET_TYPE_BOILERPLATE;
		LIBRELOG_AST_NODE_MAKE_NODE_FRIEND_BOILERPLATE;

	protected:
		RelogMagicType() = default;
};

struct RelogDirectionalType final : public IRelogType
{
		LIBRELOG_AST_NODE_ADMIT_BOILERPLATE;
		LIBRELOG_AST_NODE_GET_TYPE_BOILERPLATE;
		LIBRELOG_AST_NODE_MAKE_NODE_FRIEND_BOILERPLATE;

	public:
		enum Direction
		{
			IN,
			OUT,
			IO
		};

	public:
		Direction m_direction;

		librelogstd::synced_ptr<IRelogType> m_type;

	protected:
		// clang-format off
		RelogDirectionalType(
			Direction direction,
			librelogstd::synced_ptr<IRelogType> type
		);
		// clang-format on
};

struct RelogRangedType final : public IRelogType
{
		LIBRELOG_AST_NODE_ADMIT_BOILERPLATE;
		LIBRELOG_AST_NODE_GET_TYPE_BOILERPLATE;
		LIBRELOG_AST_NODE_MAKE_NODE_FRIEND_BOILERPLATE;

	public:
		librelogstd::synced_ptr<IRelogExpression> m_start;
		librelogstd::synced_ptr<IRelogExpression> m_end;

		librelogstd::synced_ptr<IRelogType> m_type;

	protected:
		// clang-format off
		RelogRangedType(
			librelogstd::synced_ptr<IRelogExpression> start,
			librelogstd::synced_ptr<IRelogExpression> end,
			librelogstd::synced_ptr<IRelogType> type
		);
		// clang-format on
};

struct RelogNetType final : public IRelogType
{
		LIBRELOG_AST_NODE_ADMIT_BOILERPLATE;
		LIBRELOG_AST_NODE_GET_TYPE_BOILERPLATE;
		LIBRELOG_AST_NODE_MAKE_NODE_FRIEND_BOILERPLATE;

	public:
		enum NetType
		{
			WIRE,
			WAND,
			WOR,
			TRI,
			TRIAND,
			TRIOR,
			TRI0,
			TRI1,
			SUPPLY0,
			SUPPLY1
		};

	public:
		NetType m_type;

	protected:
		// clang-format off
		RelogNetType(
			NetType type
		);
		// clang-format on
};

struct RelogVariableType final : public IRelogType
{
		LIBRELOG_AST_NODE_ADMIT_BOILERPLATE;
		LIBRELOG_AST_NODE_GET_TYPE_BOILERPLATE;
		LIBRELOG_AST_NODE_MAKE_NODE_FRIEND_BOILERPLATE;

	public:
		enum VariableType
		{
			REG
		};

	public:
		VariableType m_type;

	protected:
		// clang-format off
		RelogVariableType(
			VariableType type
		);
		// clang-format on
};

struct RelogNamedType final : public IRelogType
{
		LIBRELOG_AST_NODE_ADMIT_BOILERPLATE;
		LIBRELOG_AST_NODE_GET_TYPE_BOILERPLATE;
		LIBRELOG_AST_NODE_MAKE_NODE_FRIEND_BOILERPLATE;

	public:
		std::string m_type_name;

	public:
		librelogstd::synced_ptr<librelog::symbol::IRelogSymbol> m_symbol;

	protected:
		// clang-format off
		RelogNamedType(
			std::string type_name
		);
		// clang-format on
};

struct RelogAmbiguousIdentifier final : public IRelogExpression
{
		LIBRELOG_AST_NODE_ADMIT_BOILERPLATE;
		LIBRELOG_AST_NODE_GET_TYPE_BOILERPLATE;
		LIBRELOG_AST_NODE_MAKE_NODE_FRIEND_BOILERPLATE;
		LIBRELOG_AST_EXPRESSION_GET_EXPR_TYPE_BOILERPLATE;

	public:
		std::string m_identifier;

		librelogstd::synced_ptr<IRelogType> m_type;

	protected:
		// clang-format off
		RelogAmbiguousIdentifier(
			std::string identifier
		);
		// clang-format on
};

struct RelogParameterIdentifier final : public IRelogExpression
{
		LIBRELOG_AST_NODE_ADMIT_BOILERPLATE;
		LIBRELOG_AST_NODE_GET_TYPE_BOILERPLATE;
		LIBRELOG_AST_NODE_MAKE_NODE_FRIEND_BOILERPLATE;
		LIBRELOG_AST_EXPRESSION_GET_EXPR_TYPE_BOILERPLATE;

	public:
		std::string m_identifier;

	public:
		librelogstd::synced_ptr<librelog::symbol::RelogParameter> m_symbol;

		librelogstd::synced_ptr<IRelogType> m_type;

	protected:
		// clang-format off
		RelogParameterIdentifier(
			std::string identifier
		);
		// clang-format on
};

struct RelogGenvarIdentifier final : public IRelogExpression
{
		LIBRELOG_AST_NODE_ADMIT_BOILERPLATE;
		LIBRELOG_AST_NODE_GET_TYPE_BOILERPLATE;
		LIBRELOG_AST_NODE_MAKE_NODE_FRIEND_BOILERPLATE;
		LIBRELOG_AST_EXPRESSION_GET_EXPR_TYPE_BOILERPLATE;

	public:
		std::string m_identifier;

	public:
		librelogstd::synced_ptr<librelog::symbol::RelogGenvar> m_symbol;

		librelogstd::synced_ptr<IRelogType> m_type;

	protected:
		// clang-format off
		RelogGenvarIdentifier(
			std::string identifier
		);
		// clang-format on
};

struct RelogEntityIdentifier final : public IRelogExpression
{
		LIBRELOG_AST_NODE_ADMIT_BOILERPLATE;
		LIBRELOG_AST_NODE_GET_TYPE_BOILERPLATE;
		LIBRELOG_AST_NODE_MAKE_NODE_FRIEND_BOILERPLATE;
		LIBRELOG_AST_EXPRESSION_GET_EXPR_TYPE_BOILERPLATE;

	public:
		std::string m_identifier;

	public:
		librelogstd::synced_ptr<librelog::symbol::RelogEntity> m_symbol;

	protected:
		// clang-format off
		RelogEntityIdentifier(
			std::string identifier
		);
		// clang-format on
};

struct RelogNumberUnsigned final : public IRelogExpression
{
		LIBRELOG_AST_NODE_ADMIT_BOILERPLATE;
		LIBRELOG_AST_NODE_GET_TYPE_BOILERPLATE;
		LIBRELOG_AST_NODE_MAKE_NODE_FRIEND_BOILERPLATE;
		LIBRELOG_AST_EXPRESSION_GET_EXPR_TYPE_BOILERPLATE;

	public:
		unsigned int m_number;

		librelogstd::synced_ptr<IRelogType> m_type;

	protected:
		// clang-format off
		RelogNumberUnsigned(
			unsigned int number
		);
		// clang-format on
};

struct RelogNumberBased final : public IRelogExpression
{
		LIBRELOG_AST_NODE_ADMIT_BOILERPLATE;
		LIBRELOG_AST_NODE_GET_TYPE_BOILERPLATE;
		LIBRELOG_AST_NODE_MAKE_NODE_FRIEND_BOILERPLATE;
		LIBRELOG_AST_EXPRESSION_GET_EXPR_TYPE_BOILERPLATE;

	public:
		unsigned int m_bit_count;
		char m_base;
		std::string m_number;

		librelogstd::synced_ptr<IRelogType> m_type;

	protected:
		// clang-format off
		RelogNumberBased(
			unsigned int bit_count,
			char base,
			std::string number
		);
		// clang-format on
};

struct RelogNumberReal final : public IRelogExpression
{
		LIBRELOG_AST_NODE_ADMIT_BOILERPLATE;
		LIBRELOG_AST_NODE_GET_TYPE_BOILERPLATE;
		LIBRELOG_AST_NODE_MAKE_NODE_FRIEND_BOILERPLATE;
		LIBRELOG_AST_EXPRESSION_GET_EXPR_TYPE_BOILERPLATE;

	public:
		double m_number;

		librelogstd::synced_ptr<IRelogType> m_type;

	protected:
		// clang-format off
		RelogNumberReal(double number);
		// clang-format on
};

struct RelogString final : public IRelogExpression
{
		LIBRELOG_AST_NODE_ADMIT_BOILERPLATE;
		LIBRELOG_AST_NODE_GET_TYPE_BOILERPLATE;
		LIBRELOG_AST_NODE_MAKE_NODE_FRIEND_BOILERPLATE;
		LIBRELOG_AST_EXPRESSION_GET_EXPR_TYPE_BOILERPLATE;

	public:
		std::string m_string;

		librelogstd::synced_ptr<IRelogType> m_type;

	protected:
		// clang-format off
		RelogString(
			std::string string
		);
		// clang-format on
};

} // namespace librelog::ast

#include "ast.hxx"
