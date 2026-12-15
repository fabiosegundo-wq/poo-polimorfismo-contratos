#pragma once
#include "sensor.hpp"
#include <cmath>

class SensorNivel : public Sensor {
    double valor_ = 50.0;
public:
    explicit SensorNivel(std::string tag) : Sensor(std::move(tag)) {}
    double valor() const override { return valor_; }
    std::string unidade() const override { return "%"; }
    bool atualizar(double leitura) override {
        if (!std::isfinite(leitura) || leitura < 0 || leitura > 100) return false;
        valor_ = leitura;
        return true;
    }
    bool emAlerta() const override {
        // Nivel baixo: alerta abaixo de 20 %.
        return valor_ < 20.0;
    }
};

class SensorTemperatura : public Sensor {
    double valor_ = 25.0;
public:
    explicit SensorTemperatura(std::string tag) : Sensor(std::move(tag)) {}
    double valor() const override { return valor_; }
    std::string unidade() const override { return "C"; }
    bool atualizar(double leitura) override {
        if (!std::isfinite(leitura) || leitura < -40 || leitura > 125) return false;
        valor_ = leitura;
        return true;
    }
    bool emAlerta() const override {
        // Temperatura alta: alerta acima de 45 C.
        return valor_ > 45.0;
    }
};

class SensorPressao : public Sensor {
    double valor_ = 1.0;
public:
    explicit SensorPressao(std::string tag) : Sensor(std::move(tag)) {}
    double valor() const override { return valor_; }
    std::string unidade() const override { return "bar"; }
    bool atualizar(double leitura) override {
        // Valida antes de guardar: rejeicao preserva a ultima leitura aceita.
        if (!std::isfinite(leitura) || leitura < 0 || leitura > 10) return false;
        valor_ = leitura;
        return true;
    }
    bool emAlerta() const override {
        // Pressao alta: alerta estritamente acima de 8 bar.
        return valor_ > 8.0;
    }
};

