#pragma once

namespace nova {

// Loop de passo fixo (C9): simulação a dt fixo, desacoplada do tempo real.
// Render interpola por alpha entre estados (cliente). Servidor headless apenas
// pisa N vezes. Padrão: 60 Hz.
class FixedStep {
public:
    explicit FixedStep(double hz = 60.0) : dt_(1.0 / hz) {}

    double dt() const { return dt_; }

    // Acumula tempo real e devolve quantos passos fixos rodar neste frame.
    int pump(double real_delta) {
        acc_ += real_delta;
        int steps = 0;
        while (acc_ >= dt_) { acc_ -= dt_; ++steps; }
        return steps;
    }
    double alpha() const { return acc_ / dt_; }   // interpolação de render

private:
    double dt_;
    double acc_ = 0.0;
};

} // namespace nova
