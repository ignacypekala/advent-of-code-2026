CPPC=g++
CPPFLAGS=--std=c++23 -g

day%/part1: day%/part1.cpp
	$(CPPC) $(CPPFLAGS) $< -o $@

day%/part2: day%/part2.cpp
	$(CPPC) $(CPPFLAGS) $< -o $@
