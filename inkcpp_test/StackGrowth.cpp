#include "catch.hpp"

#include <story.h>
#include <globals.h>
#include <runner.h>

#include <string>

using namespace ink::runtime;

SCENARIO("a story that loops back to a hub keeps its storage level", "[stack][regression][runtime]")
{
	GIVEN("a hub with a redeclared temporary, a recursive thread, tunnels and a changed global")
	{
		std::unique_ptr<story> ink{story::from_file(INK_TEST_RESOURCE_DIR "StackGrowth.bin")};
		globals                globs  = ink->new_globals();
		runner                 thread = ink->new_runner(globs);

		WHEN("it is played for 1000 choices")
		{
			enum { RuntimeStack, ReferenceStack, GlobalVariables, Kinds };
			int  early_peak[Kinds] = {};
			int  late_peak[Kinds]  = {};
			bool rounds_counted    = true;
			for (int round = 0; round < 1000; ++round) {
				std::string text = thread->getall();
				rounds_counted   = rounds_counted
				                && text.find("Round " + std::to_string(round) + ".") != std::string::npos;

				auto used         = thread->statistics();
				int  sizes[Kinds] = {
          used.runtime_stack.size, used.runtime_ref_stack.size, globs->statistics().variables.size
        };
				int* peak = round < 100 ? early_peak : round >= 900 ? late_peak : nullptr;
				for (int kind = 0; peak && kind < Kinds; ++kind) {
					peak[kind] = sizes[kind] > peak[kind] ? sizes[kind] : peak[kind];
				}
				REQUIRE(thread->has_choices()); // guard
				thread->choose(round % thread->num_choices());
			}

			THEN("the story still counts its rounds")
			{
				REQUIRE(rounds_counted);
			}
			THEN("no storage grows: late peaks do not pass the early ones")
			{
				REQUIRE(late_peak[RuntimeStack] <= early_peak[RuntimeStack]);
				REQUIRE(late_peak[ReferenceStack] <= early_peak[ReferenceStack]);
				REQUIRE(late_peak[GlobalVariables] <= early_peak[GlobalVariables]);
			}
		}
	}
}

SCENARIO("a tunnel onwards to a target leaves no tunnel behind", "[stack][regression][runtime]")
{
	GIVEN("a tunnel that returns onwards (->-> u) to a knot that tries to return again")
	{
		std::unique_ptr<story> ink{story::from_file(INK_TEST_RESOURCE_DIR "TunnelOnwards.bin")};
		runner                 thread = ink->new_runner();

		THEN("the second return finds no tunnel, as in inkle's runtime")
		{
			REQUIRE(thread->getline() == "In t.\n");
			REQUIRE_THROWS(thread->getall());
		}
	}
}
