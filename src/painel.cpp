#include "painel.hpp"
#include <iomanip>
#include <sstream>

std::string linhaPainel(const Sensor& sensor) {
    // So o contrato Sensor e consultado: valor(), unidade() e emAlerta() sao virtuais,
    // e a chamada pela referencia a base alcanca a implementacao do objeto recebido.
    std::ostringstream linha;
    linha << sensor.tag() << ": " << std::fixed << std::setprecision(1) << sensor.valor() << ' '
          << sensor.unidade() << " | " << (sensor.emAlerta() ? "ALERTA" : "OK");
    return linha.str();
}
