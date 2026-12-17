#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include <doctest/doctest.h>
#include "HeaderParser.hpp"

TEST_CASE("HeaderParser initial stub") {
	auto res = mailgw::parse_mail_headers("Subject: Test\n\n");
	CHECK_FALSE(res.has_value());
}
