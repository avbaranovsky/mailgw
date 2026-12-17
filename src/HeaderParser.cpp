#include "HeaderParser.hpp"

namespace mailgw {
	std::optional<std::string_view> ParsedHeaders::get(std::string_view /*key*/) const {
		return std::nullopt;
	}
	
	std::optional<ParsedHeaders> parse_mail_headers(std::string_view /*raw_message*/) {
		return std::nullopt;
	}
	
}

