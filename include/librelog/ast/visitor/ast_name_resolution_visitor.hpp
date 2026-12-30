#pragma once

#include "ast_name_resolution_visitor.h"

#include <librelog/ast/ast.hpp>

#include <librelog/error_handler.hpp>

namespace librelog::ast
{

class RelogNameResolutionNodeVisitor final : public IRelogNodeVisitor
{
		LIBRELOG_AST_VISITOR_VISIT_BOILERPLATE;

	public:
		enum NameResolutionNodeVisitorError
		{
			IDENTIFIER_REDECLARATION,
			IDENTIFIER_NOT_FOUND,
			MODULE_REDEFINITION,
			NAMED_PARAMETER_NOT_FOUND,
			NAMED_CONNECTION_NOT_FOUND,
			PARAMETER_MISMATCH,
			CONNECTION_MISMATCH
		};

	protected:
		ErrorHandler<DetailedError<NameResolutionNodeVisitorError>> m_err_handler;

	public:
		// clang-format off
		RelogNameResolutionNodeVisitor(
			ErrorHandler<DetailedError<NameResolutionNodeVisitorError>> err_handler
		);
		// clang-format on

	protected:
		bool checkIdentifierAvailability(IRelogNode& node, std::string& identifier);
};

} // namespace librelog::ast

#include "ast_name_resolution_visitor.hxx"
