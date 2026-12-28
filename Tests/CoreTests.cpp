#include <catch2/catch_test_macros.hpp>
#include <catch2/catch_version.hpp>

TEST_CASE("CoreTests를 실행하면 연결된 Catch2의 주 버전은 3이다", "[Core]") {
	const auto& version = Catch::libraryVersion();

	REQUIRE(version.majorVersion == 3);
}
