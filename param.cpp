#include "param.h"

namespace {
constexpr int kDefaultSize = 512;
constexpr double kDefaultFunctionSizeMm = 1.0;
}

Param::Param() {
    Reset();
}

void Param::Reset() {
    m_iSize = kDefaultSize;
    m_dFunctionSize = kDefaultFunctionSizeMm;
    m_bIsCircle = true;
    RecalculateSteps();
}

void Param::RecalculateSteps() {
    if (m_iSize <= 0 || m_dFunctionSize <= 0) {
        m_dStepFunction = 0;
        m_dStepSpectr = 0;
        return;
    }
    // Линейный шаг в плоскости функции: размер апертуры / N
    m_dStepFunction = m_dFunctionSize / static_cast<double>(m_iSize);
    // Для ДПФ: шаг в пространстве частот Δu = 1 / (N·Δx) = 1/L [1/мм]
    m_dStepSpectr = 1.0 / m_dFunctionSize;
}
