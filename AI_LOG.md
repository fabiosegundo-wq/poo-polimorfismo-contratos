# Rastreabilidade de IA

| Pedido ao agente | Aceito/rejeitado | Justificativa técnica e verificação |
|---|---|---|
| 15/12/2026, Claude Code (Claude Opus 5.5): completar a etapa 01 (alerta de nível e temperatura e o painel) em C++ e Python | Aceito: `emAlerta()` de nível devolve `valor_ < 20` e o de temperatura `valor_ > 45`; `linhaPainel` monta `TAG: VALOR UNIDADE \| ESTADO` com `ostringstream`, `fixed` e `setprecision(1)` (em Python, `:.1f`) | O painel só chama `tag()`, `valor()`, `unidade()` e `emAlerta()` de `Sensor`, sem `isinstance`, cast ou seleção por classe. Conferido com `make test ETAPA=01` (inclui o `SensorTeste` desconhecido do painel) e `make run` nas duas linguagens |
