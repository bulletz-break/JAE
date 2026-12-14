/**
 * @file src/diagnostics/manager/manager.cpp
 * @brief Implementação do gerenciador de diagnósticos
 * 
 * @author Luiz Eurico da Silva Neto
 * @date 14/12/2026
 * @version 0.0.0
 */
#include <cstdint>

#include "diagnostics/manager/types.hpp"
#include "diagnostics/manager/manager.hpp"

namespace Diagnostics {
    Manager::Manager() {
        reportEx(Severity::Info, DiagnosticCode::Initialized);
    }

    void Manager::report(const Report& report) {
        for (ReportCountType i = 0; i < activeReports_; ++i) {
            auto& entry = reports_[i];

            // Diagnósticos diferentes ou não encontrado. Próximo item
            if (entry.report.code != report.code ||
                entry.report.componentId != report.componentId ||
                entry.report.instanceId != report.instanceId) {continue;}

            // Atualização de criticidade. Reiniciando apresentação
            if (entry.report.severity != report.severity) {
                entry.report.severity = report.severity;
                entry.sequence = ++nextSequence_;
                entry.pendingSinks = entry.requiredSinks;
            } else if (entry.pendingSinks == 0) {
                entry.sequence = ++nextSequence_;
                entry.pendingSinks = entry.requiredSinks;
            }

            return; // Diagnóstico existente
        }

        if(activeReports_ >= kMaxActiveReports) {return;}

        reports_[activeReports_] = {
            ++nextSequence_,
            report,
            activeSinks_,
            activeSinks_
        };
        ++activeReports_;
    }

    void Manager::setActiveSinks(SinkType sinks) {
        // Garantindo que apenas sinks definidos sejam ativados
        sinks &= static_cast<SinkType>(
            static_cast<SinkType>(Sink::Serial) |
            static_cast<SinkType>(Sink::Led) |
            static_cast<SinkType>(Sink::WebServer)
        );

        if (activeSinks_ == sinks) {return;}

        activeSinks_ = sinks;

        for (ReportCountType i = 0; i < activeReports_; ++i) {
            auto& entry = reports_[i];

            entry.requiredSinks = activeSinks_;
            entry.pendingSinks = activeSinks_;
            entry.sequence = ++nextSequence_;
        }
    }

    void Manager::reportEx(Severity severity, DiagnosticCode code) {
        report({
            0,
            Component::Diagnostics,
            severity,
            static_cast<DiagnosticCodeType>(code)
        });
    }
} // namespace Diagnostics