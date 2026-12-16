/**
 * @file include/diagnostics/manager.hpp
 * @brief Gerenciador dos diagnósticos
 * 
 * @author Luiz Eurico da Silva Neto
 * @date 14/12/2026
 * @version 0.0.0
 */
#pragma once

#include <cstdint>
#include <optional>
#include <array>

#include "types.hpp"

namespace Diagnostics {
    class Manager {
        public:
            using SinkType = std::uint8_t;

            /// @brief Identificador para registrar diagnóstico como exibido por cada exibidor
            enum class Sink : SinkType {
                /// @brief Serial. Bit 0
                Serial = 1 << 0,

                /// @brief Led. Bit 1
                Led = 1 << 1,

                /// @brief Servidor WiFi AP. Bit 2
                WebServer = 1 << 2
            };

            /// @brief Diagnóstico pendente de exibição
            struct PendingReport {
                /// @brief Contador do diagnóstico
                std::uint32_t sequence;

                /// @brief Dados do diagnóstico
                Report report;
            };

            Manager();

            /**
             * @brief Solicita o registro de um diagnóstico
             * 
             * @param report Diagnóstico a ser registrado
             */
            void report(const Report& report);

            /**
             * @brief Informa a resolução de um diagnóstico
             * 
             * @param report Diagnóstico a ser removido
             */
            void resolve(const Report& report);

            /**
             * @brief Retorna o diagnóstico atual da fila, caso ainda esteja pendente para o Sink
             * 
             * @param sink Sink solicitante
             * 
             * @return O próximo diagnóstico ainda não exibido pelo sink solicitante se existir
             */
            std::optional<PendingReport> getNextPendingReport(const Sink sink) const;

            /**
             * @brief Registra um diagnóstico como já exibido pelo sink
             * 
             * @param sequence Contador do diagnóstico
             * @param sink Sink solicitante
             */
            void acknowledge(const std::uint32_t sequence, const Sink sink);

            /**
             * @brief Atualiza os Sinks que participarão da exibição dos diagnósticos
             * 
             * @param sinks Sinks que devem exibir os diagnósticos
             */
            void setActiveSinks(SinkType sinks);

            /**
             * @brief Gera e retorna o InstanceID para o reporter
             * 
             * @return O InstanceID a ser utilizado pelo reporter solicitante
             */
            std::uint8_t getNextInstanceId();

        private:
            /// @brief Tipo para o contador e limite de diagnósticos simultâneos
            using ReportCountType = std::uint8_t;

            /// @brief Limite de diagnósticos ativos simultaneamente
            static constexpr ReportCountType kMaxActiveReports{64};

            /// @brief Registro para controle interno de diagnósticos pelo gerenciador
            struct ReportEntry {
                /// @brief Contador do diagnóstico
                std::uint32_t sequence;

                /// @brief Dados do diagnóstico
                Report report;

                /// @brief Sinks que precisam confirmar para liberação do diagnóstico
                SinkType requiredSinks;

                /// @brief Sinks que ainda não confirmaram exibição
                SinkType pendingSinks;
            };

            /// @brief Códigos de diagnóstico
            enum class DiagnosticCode : DiagnosticCodeType  {
                Initialized = 0
            };

            /// @brief Contagem de diagnósticos registrados
            std::uint32_t nextSequence_{0};

            /// @brief Diagnósticos ativos
            std::array<ReportEntry, kMaxActiveReports> reports_{};

            /// @brief Contagem de Reporters instanciados
            std::uint8_t nextInstanceId_{0};

            /// @brief Contagem de diagnósticos ativos
            ReportCountType activeReports_{0};

            /// @brief Sinks (exibidores) que devem confirmar a exibição para liberar o diagnóstico da fila
            std::uint8_t activeSinks_{static_cast<SinkType>(Sink::Led)};

            /**
             * @brief Reporta um diagnóstico interno para a fila de diagnósticos
             * 
             * @param severity Grau de criticidade
             * @param code Código do diagnóstico
             */
            void reportEx(Severity severity, DiagnosticCode code);
    };
} // namespace Diagnostics