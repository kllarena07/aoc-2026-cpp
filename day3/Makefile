.PHONY: run run1 run2
run: run1 run2

run1: part1
	./part1

run2: part2
	./part2

part1 part2: %: %.cpp
	$(CXX) $(CXXFLAGS) -o $@ $<
