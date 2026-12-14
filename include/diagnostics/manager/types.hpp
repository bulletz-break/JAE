/**
 * @file include/diagnostics/manager/types.hpp
 * @brief Tipos auxiliares para o gerenciamento de diagnósticos
 * 
 * @author Luiz Eurico da Silva Neto
 * @date 14/12/2026
 * @version 0.0.0
 */

#pragma once

#include <cstdint>

namespace Diagnostics {
    /// @brief Tipo utilizado pelos enums de códigos de diagnóstico
    using DiagnosticCodeType = std::uint8_t;

    /// @brief Nível de severidade do diagnóstico
    enum class Severity : std::uint8_t {
        Info = 0,
        Warning = 1,
        Error = 2,
        Critical = 3
    };

    /// @brief Componentes que podem reportar diagnósticos
    enum class Component : std::uint8_t {
        Unknown,

        // Controller
        Controller,
        ControllerButtons,

        // Network
        Network,
        NetworkClient,
        NetworkGateway,

        // Diagnostics
        Diagnostics,
        DiagnosticsSerialSink,
        DiagnosticsLedSink,

        // HID
        HID,
        HIDUSB,
        HIDBLE,

        // Power
        Power,

        // Storage
        Storage,

        // Maintenance
        Maintenance,
        MaintenanceWebServer,
        MaintenanceOTA
    };

    /// @brief Registro de diagnóstico
    struct Report {
        /// @brief Identificador da instância do Reporter
        std::uint8_t instanceId;

        /// @brief Identificador do componente responsável pelo diagnóstico
        Component componentId;

        /// @brief Grau de criticidade
        Severity severity;

        /// @brief Código do diagnóstico
        DiagnosticCodeType code;
    };
} // namespace Diagnostics