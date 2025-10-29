# Compila TODO lo que haya en src/*.cpp y busca headers en include/
# Estructura esperada:
#  include/*.h
#  src/*.cpp
#  scripts/plot_NPepas.gp
#  results/ (se crea al correr)

CXX      := g++
CXXFLAGS := -std=c++17 -O2 -Wall -Wextra -Iinclude

BIN_DIR  := bin
BIN_EXE  := $(BIN_DIR)/exe
SRC      := $(wildcard src/*.cpp)

# mkdir -p (Unix/MSYS/WSL). En Windows-Mingw suele funcionar igual.
MKDIR_P  := mkdir -p

.PHONY: all run view clean

all: $(BIN_EXE)

$(BIN_EXE): $(SRC) | $(BIN_DIR)
	$(CXX) $(CXXFLAGS) -o $@ $(SRC)

$(BIN_DIR):
	$(MKDIR_P) $(BIN_DIR)

run: all
	$(MKDIR_P) results
	$(BIN_EXE)

# Genera gráficas (asegúrate de tener scripts/plot_NPepas.gp)
view:
	$(MKDIR_P) graph
	gnuplot scripts/plot_NPepas.gp
	python3 scripts/poincare.py
	python3 scripts/plot_Npepas.py


clean:
	rm -rf $(BIN_DIR)
	rm -rf results
	rm -rf graph
	rm -rf documents/doc_output
	
# ---------------------------------------------------------------------------
# Documentación técnica (Doxygen + LaTeX → PDF)
# ---------------------------------------------------------------------------

docs:
	doxygen documents/Doxyfile
	@cd documents/doc_output/latex && make
	@echo "✅ Documentación generada en: documents/doc_output/latex/refman.pdf"
	@xdg-open documents/doc_output/latex/refman.pdf > /dev/null 2>&1 &


