/*
 * The `location_reference.*` files explicilty implement the LocationReference
 * type that would otherwise be bison-generated. This is done intentionally so
 * that project structure makes sense.
 */

#pragma once

#include <librelog/utility/interner.hpp>

#include <iostream>
#include <memory>
#include <string>

namespace librelog
{

extern Interner<std::string> fnmgr;

class PositionReference final
{
	public:
		const std::string* filename;
		int line;
		int column;

	public:
		// clang-format off
		explicit PositionReference(
			const std::string* filename_,
			int line_ = 1,
			int column_ = 1
		);
		// clang-format on

		// clang-format off
		explicit PositionReference(
			std::string filename_,
			int line_ = 1,
			int column_ = 1
		);
		// clang-format on

		// clang-format off
		void initialize(
			const std::string* filename_,
			int line_ = 1,
			int column_ = 1
		);
		// clang-format on

		void lines(int count = 1);

		void columns(int count = 1);

	public:
		std::string string() const;

	protected:
		inline int add_(int lhs, int rhs, int min);
};

inline PositionReference&
operator+=(PositionReference& res, int width);

inline PositionReference
operator+(PositionReference res, int width);

inline PositionReference&
operator-=(PositionReference& res, int width);

inline PositionReference
operator-(PositionReference res, int width);

template<typename CharType>
std::basic_ostream<CharType>&
operator<<(std::basic_ostream<CharType>& ostr, const PositionReference& pos);

class LocationReference final
{
	public:
		PositionReference begin;
		PositionReference end;
		bool advance_lock = false;

	public:
		// clang-format off
		LocationReference(
			const PositionReference& begin_,
			const PositionReference& end_
		);
		// clang-format on

		// clang-format off
		explicit LocationReference(
			const PositionReference& pos_ref
		);
		// clang-format on

		// clang-format off
		explicit LocationReference(
			const std::string* filename,
			int line = 1,
			int column = 1
		);
		// clang-format on

		// clang-format off
		explicit LocationReference(
			std::string filename = "",
			int line = 1,
			int column = 1
		);
		// clang-format on

		// clang-format off
		LocationReference(
			std::shared_ptr<LocationReference>& ref
		);
		// clang-format on

		// clang-format off
		void initialize(
			const std::string* filename,
			int line = 1,
			int column = 1
		);
		// clang-format on

		void sync(LocationReference& ref);

		void sync(std::shared_ptr<LocationReference>& ref);

	public:
		void step();

		void step_back();

		void columns(int count = 1);

		void lines(int count = 1);

		void newline();

		std::shared_ptr<LocationReference> separate_columns(int count = 1);

	public:
		std::string string() const;

		template<typename CharType>
		void printout(std::basic_ostream<CharType>& ostr, const char* preamble = "");
};

inline LocationReference&
operator+=(LocationReference& res, const LocationReference& end);

inline LocationReference
operator+(LocationReference res, const LocationReference& end);

inline LocationReference&
operator+=(LocationReference& res, int width);

inline LocationReference
operator+(LocationReference res, int width);

inline LocationReference&
operator-=(LocationReference& res, int width);

inline LocationReference
operator-(LocationReference res, int width);

template<typename CharType>
std::basic_ostream<CharType>&
operator<<(std::basic_ostream<CharType>& ostr, const LocationReference& loc);

} // namespace librelog

#include "location_reference.hxx"
