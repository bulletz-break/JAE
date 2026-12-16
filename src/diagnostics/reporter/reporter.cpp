/**
 * @file src/diagnostics/reporter/reporter.cpp
 * @brief Implementação do reportador de diagnósticos
 * 
 * @author Luiz Eurico da Silva Neto
 * @date 16/12/2026
 * @version 0.0.0
 */

#include "diagnostics/manager/types.hpp"
#include "diagnostics/manager/manager.hpp"
#include "diagnostics/reporter/reporter.hpp"

namespace Diagnostics {
    Reporter::Reporter(Manager& manager, Component component):
    manager_(manager),
    component_(component),
    instanceId_(manager_.getNextInstanceId()) {}

    void Reporter::report(Severity severity, DiagnosticCodeType code) {
        manager_.report(Report{
            instanceId_,
            component_,
            severity,
            code
        });
    }

    void Reporter::resolve(DiagnosticCodeType code) {
        manager_.resolve(Report{
            instanceId_,
            component_,
            // A criticidade não é usada para a remoção
            // Usado apenas para manter o contrato do Report
            Severity::Info,
            code,
        });
    }
} // namespace Diagnostics