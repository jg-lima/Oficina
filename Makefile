BUILD := build
# make GUI=OFF constroi so o nucleo e o terminal, sem procurar o Qt
GUI ?= ON
.PHONY: all roda verifica limpa

all:
	cmake -S . -B $(BUILD) -DOFICINA_GUI=$(GUI)
	cmake --build $(BUILD)

roda: all
	./$(BUILD)/oficina

verifica: all
	@ultima=$$(./$(BUILD)/oficina | tail -n 1); \
	if [ "$$ultima" = "vivos=0" ]; then echo "verifica: OK"; \
	else echo "verifica: FALHOU (ultima linha: '$$ultima')"; exit 1; fi

limpa:
	rm -rf $(BUILD)
