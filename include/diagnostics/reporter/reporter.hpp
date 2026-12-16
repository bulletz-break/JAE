/**
 * @file include/diagnostics/reporter/reporter.hpp
 * @brief Faz a ponte entre o componente / módulo e o gerenciador de diagnósticos
 * 
 * @author Luiz Eurico da Silva Neto
 * @date 16/12/2026
 * @version 0.0.0
 */
#pragma once

#include <cstdint>

#include "diagnostics/manager/types.hpp"
#include "diagnostics/manager/manager.hpp"

namespace Diagnostics {
    class Reporter {
        public:
            /**
             * @brief Inicializa e configura o reportador de diagnósticos
             * 
             * @param manager Referência do gerenciador de diagnósticos
             * @param component Componente que reportará
             */
            explicit Reporter(Manager& manager, Component component);

            /**
             * @brief Envia um diagnóstico ao gerenciador
             * 
             * @param severity Criticidade do diagnóstico
             * @param code Código do diagnóstico
             */
            void report(Severity severity, DiagnosticCodeType code);

            /**
             * @brief Solicita a remoção de um diagnóstico ao gerenciador
             * 
             * @param code Código do diagnóstico
             */
            void resolve(DiagnosticCodeType code);
        private:
            /// @brief Referência do gerenciador de diagnósticos
            Manager& manager_;

            /// @brief Tipo de componente que gerará os diagnósticos
            const Component component_{Component::Unknown};

            /// @brief Identificador do reportador
            const std::uint8_t instanceId_{0};
    };
} // namespace Diagnostics