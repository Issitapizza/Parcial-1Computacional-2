CXX      := g++
CXXFLAGS := -std=c++17 -O2 -Wall -Wextra -Iinclude

BIN_DIR  := bin
BIN_EXE  := $(BIN_DIR)/exe
SRC      := $(wildcard src/*.cpp)

MKDIR_P  := mkdir -p

all:
	$(MKDIR_P) $(BIN_DIR)
	$(CXX) $(CXXFLAGS) -o $(BIN_EXE) $(SRC)

run: all
	$(MKDIR_P) results
	$(BIN_EXE)

view:
	$(MKDIR_P) graph
	# --- Generar gráficas con Gnuplot ---
	gnuplot scripts/plot_chua.gp
	python3 scripts/poincare.py
	# --- Generar gráficas con Python ---
	# python3 scripts/plot_chua.py
clean:
	rm -rf bin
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
