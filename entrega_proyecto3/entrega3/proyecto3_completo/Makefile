CXX      = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -I. -MMD -MP

FUENTES = main.cpp $(filter-out pruebas/%, $(wildcard */*.cpp))
OBJETOS = $(FUENTES:.cpp=.o)

taller_mecanico: $(OBJETOS)
	$(CXX) $(CXXFLAGS) -o $@ $(OBJETOS)

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f $(OBJETOS) $(OBJETOS:.o=.d) taller_mecanico

-include $(OBJETOS:.o=.d)

.PHONY: clean
