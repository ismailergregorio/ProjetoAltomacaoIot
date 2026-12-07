// ========================================
// PREENCHER PAINEL MQTT ATUAL
// ========================================

function renderizarConfigMqtt(dados) {

    document.getElementById("mqtt-current-broker").textContent =
        dados.broker_address || "--";

    document.getElementById("mqtt-current-port").textContent =
        dados.port || "--";

    document.getElementById("mqtt-current-client").textContent =
        dados.device_id || "--";

    document.getElementById("mqtt-current-user").textContent =
        dados.username || "--";

    document.getElementById("mqtt-current-password").textContent =
        dados.password_configured ? "Configurada" : "Não configurada";

    document.getElementById("mqtt-current-status-topic").textContent =
        dados.status_topic || "--";

    document.getElementById("mqtt-current-telemetry-topic").textContent =
        dados.telemetry_topic || "--";

    document.getElementById("mqtt-current-command-topic").textContent =
        dados.command_topic || "--";

    document.getElementById("mqtt-current-response-topic").textContent =
        dados.response_topic || "--";


    // Estado da conexão

    const status = document.getElementById("mqtt-current-state");

    if (dados.connected) {

        status.textContent = "Conectado";
        status.className = "state-badge good";

    } else {

        status.textContent = "Desconectado";
        status.className = "state-badge bad";
    }
}


// ========================================
// PREENCHER FORMULÁRIO
// ========================================

function preencherFormularioMqtt(dados) {

    document.getElementById("mqtt-server").value =
        dados.broker_address || "";

    document.getElementById("mqtt-port-input").value =
        dados.port || 1883;

    document.getElementById("mqtt-client").value =
        dados.device_id || "";

    document.getElementById("mqtt-user").value =
        dados.username || "";

    document.getElementById("mqtt-publish").value =
        dados.telemetry_topic || "";

    document.getElementById("mqtt-subscribe").value =
        dados.command_topic || "";

    // A API informa apenas se existe senha configurada.
    // Não existe senha disponível para preencher o input.
}


// ========================================
// INICIALIZAR PÁGINA MQTT
// ========================================

export async function iniciarMqtt(dados) {

    renderizarConfigMqtt(dados);

    preencherFormularioMqtt(dados);

    if (window.lucide) {
        window.lucide.createIcons();
    }
}