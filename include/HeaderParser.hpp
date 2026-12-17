#pragma once

#include <optional>
#include <string>
#include <string_view>
#include <vector>

namespace mailgw {
	
	struct Header {
		std::string name;
		std::string value;
	};
	
	struct ParsedHeaders {
		std::vector<Header> headers;
		std::size_t body_offset = 0;
		
		[[nodiscard]] std::optional<std::string_view> get(std::string_view key) const;
	};
	
	[[nodiscard]] std::optional<ParsedHeaders> parse_mail_headers(std::string_view raw_message);
}
