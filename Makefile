CXXFLAGS = -std=c++20 -O3 -Wall -Wextra -Wpedantic -Werror

study tests: %: %.cpp study.hpp policies.hpp model.hpp
	$(CXX) $(CXXFLAGS) $< -o $@

.PHONY: check
check: tests study
	./tests
	python3 -m unittest
