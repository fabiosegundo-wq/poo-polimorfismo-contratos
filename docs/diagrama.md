# Modelo do painel e dos sensores

`Sensor` é uma classe abstrata: em C++ as quatro operações do contrato são virtuais puras
(`= 0`) e em Python são `@abstractmethod` de uma `ABC`. As três especializações implementam o
contrato. O painel é uma função livre (`linhaPainel` / `linha_painel`) que **depende** de
`Sensor`: recebe uma referência, consulta e não guarda nem possui o sensor.

```mermaid
classDiagram
    class Sensor {
        <<abstract>>
        -tag_: string
        #Sensor(tag)
        +tag() string
        +valor()* double
        +unidade()* string
        +atualizar(leitura)* bool
        +emAlerta()* bool
    }
    class SensorNivel {
        -valor_: double = 50
        +valor() double
        +unidade() string
        +atualizar(leitura) bool
        +emAlerta() bool
    }
    class SensorTemperatura {
        -valor_: double = 25
        +valor() double
        +unidade() string
        +atualizar(leitura) bool
        +emAlerta() bool
    }
    class SensorPressao {
        -valor_: double = 1
        +valor() double
        +unidade() string
        +atualizar(leitura) bool
        +emAlerta() bool
    }
    class Painel {
        <<função livre>>
        +linhaPainel(sensor: Sensor&) string
    }
    Sensor <|-- SensorNivel
    Sensor <|-- SensorTemperatura
    Sensor <|-- SensorPressao
    Painel ..> Sensor : consulta pelo contrato
```

| Especialização | Faixa válida | Unidade | Alerta |
|---|---|---|---|
| `SensorNivel` | 0..100 | % | `valor < 20` |
| `SensorTemperatura` | -40..125 | C | `valor > 45` |
| `SensorPressao` | 0..10 | bar | `valor > 8` |

## Por que a pressão não exigiu mudar o cliente

O painel só conhece as operações de `Sensor`. Cada chamada `sensor.valor()`, `sensor.unidade()`
e `sensor.emAlerta()` é virtual, então alcança a implementação do objeto recebido (despacho
dinâmico). `SensorPressao` cumpre o mesmo contrato (valida antes de guardar, rejeita sem alterar
o estado, decide o próprio alerta) e por isso entra no mesmo painel sem nenhum `if` de tipo. Só o
`main` conhece as classes concretas, porque é ele que cria os objetos.

## Sequência do painel

```mermaid
sequenceDiagram
    participant M as main
    participant P as linhaPainel
    participant S as pressao:SensorPressao
    M->>S: atualizar(8.5)
    S-->>M: true
    M->>P: linhaPainel(pressao)
    P->>S: tag(), valor(), unidade(), emAlerta()
    S-->>P: "PT-301", 8.5, "bar", true
    P-->>M: "PT-301: 8.5 bar | ALERTA"
```
