
/*
 * ESP Manager - JavaScript
 * Comunicação entre a interface e o ESP32 / ESP8266
 */

const API_BASE = "";
const REFRESH_INTERVAL = 3000;

let toastTimer;

const $ = (id) => document.getElementById(id);

// ==========================================
// 1. COMUNICAÇÃO COM A API
// ==========================================

async function apiRequest(path, options = {}) {
    const config = {
        method: options.method || "GET",
        headers: {
            "Content-Type": "application/json"
        },
        cache: "no-store"
    };

    if (options.body !== undefined) {
        config.body = JSON.stringify(options.body);
    }

    const response = await fetch(`${API_BASE}${path}`, config);
    const raw = await response.text();

    let data = {};

    try {
        data = raw ? JSON.parse(raw) : {};
    } catch {
        data = { message: raw };
    }

    if (!response.ok) {
        throw new Error(
            data.message || data.error || `Erro HTTP ${response.status}`
        );
    }

    return data;
}

// ==========================================
// 2. NOTIFICAÇÕES
// ==========================================

function showToast(message) {
    const toast = $("toast");

    if (!toast) return;

    toast.textContent = message;
    toast.classList.add("show");

    clearTimeout(toastTimer);

    toastTimer = setTimeout(() => {
        toast.classList.remove("show");
    }, 3500);
}

// ==========================================
// 3. ESTADO DA CONEXÃO
// ==========================================

function setConnection(online) {
    const pill = $("connection-pill");

    if (pill) {
        pill.classList.toggle("offline", !online);

        const label = pill.querySelector("span");

        if (label) {
            label.textContent = online
                ? "Dispositivo online"
                : "Sem comunicação";
        }
    }

    const dot = $("side-dot");

    if (dot) {
        dot.style.background = online
            ? "#22c55e"
            : "#ef4444";
    }
}

// ==========================================
// 4. FORMATAÇÃO DE DADOS
// ==========================================

function setText(id, value) {
    const element = $(id);

    if (
        element &&
        value !== undefined &&
        value !== null &&
        value !== ""
    ) {
        element.textContent = value;
    }
}

function formatUptime(seconds = 0) {
    const value = Math.max(0, Number(seconds) || 0);

    const days = Math.floor(value / 86400);
    const hours = Math.floor((value % 86400) / 3600);
    const minutes = Math.floor((value % 3600) / 60);
    const secs = Math.floor(value % 60);

    return `${days}d ${String(hours).padStart(2, "0")}:${String(minutes).padStart(2, "0")}:${String(secs).padStart(2, "0")}`;
}

function formatBytes(bytes) {
    const value = Number(bytes);

    if (!Number.isFinite(value)) return "--";

    if (value >= 1048576) {
        return `${(value / 1048576).toFixed(2)} MB`;
    }

    if (value >= 1024) {
        return `${(value / 1024).toFixed(0)} KB`;
    }

    return `${value} B`;
}

function setBadge(id, label, state = "neutral") {
    const element = $(id);

    if (!element) return;

    element.textContent = label;
    element.className = `state-badge ${state}`;
}

// ==========================================
// 5. ATUALIZAÇÃO DO PAINEL
// ==========================================

function renderStatus(data) {

    const device = data.device || data.platform || "ESP";

    const uptime = formatUptime(
        data.uptime ?? data.uptimeSeconds
    );

    const heap = data.freeHeap ?? data.free_heap;

    const clients =
        data.clients ?? data.connectedClients ?? "--";

    const ip = data.ip || data.apIp || "192.168.4.1";

    const rssi = data.rssi ?? data.wifiRssi;

    const wifiConnected = Boolean(
        data.wifiConnected ?? data.stationConnected
    );

    const mqttConnected = Boolean(data.mqttConnected);

    // Dispositivo
    setText("metric-device", device);
    setText("metric-model", data.model || "Microcontrolador");

    // Uptime
    setText("metric-uptime", uptime);

    // Memória
    setText("metric-heap", formatBytes(heap));
    setText("heap-detail", `Memória livre: ${formatBytes(heap)}`);

    const totalHeap = Number(
        data.totalHeap ?? data.total_heap
    );

    if (
        Number(heap) >= 0 &&
        totalHeap > 0 &&
        $("heap-bar")
    ) {
        const percentage = Math.min(
            100,
            Number(heap) / totalHeap * 100
        );

        $("heap-bar").style.width = `${percentage}%`;
    }

    // Clientes
    setText("metric-clients", clients);

    // Informações laterais
    setText("side-device", device);
    setText("side-ip", ip);

    // Wi-Fi
    setText("wifi-ip", ip);

    setText(
        "wifi-ssid",
        data.ssid ||
        data.wifiSsid ||
        (wifiConnected ? "Conectado" : "Não conectado")
    );

    setText(
        "wifi-rssi",
        rssi !== undefined ? `${rssi} dBm` : "--"
    );

    setText("wifi-mode", data.wifiMode || "Access Point");

    setBadge(
        "wifi-state",
        wifiConnected ? "Conectado" : "Access Point ativo",
        wifiConnected ? "good" : "neutral"
    );

    // MQTT
    setText("mqtt-host", data.mqttHost || "--");
    setText("mqtt-port", data.mqttPort || "1883");
    setText("mqtt-pub", data.publishTopic || "--");
    setText("mqtt-sub", data.subscribeTopic || "--");

    setBadge(
        "mqtt-state",
        mqttConnected ? "Conectado" : "Desconectado",
        mqttConnected ? "good" : "neutral"
    );

    setBadge(
        "mqtt-form-state",
        mqttConnected ? "Conectado" : "Não conectado",
        mqttConnected ? "good" : "neutral"
    );

    // Telemetria
    setText(
        "telemetry-rssi",
        rssi !== undefined ? `${rssi} dBm` : "--"
    );

    setText("telemetry-heap", formatBytes(heap));
    setText("telemetry-uptime", uptime);

    setText(
        "last-update",
        new Date().toLocaleTimeString("pt-BR")
    );

    if (rssi !== undefined && $("rssi-bar")) {
        const percentage = Math.max(
            0,
            Math.min(100, (Number(rssi) + 100) * 2)
        );

        $("rssi-bar").style.width = `${percentage}%`;
    }

    // Página de telemetria
    setText("detail-heap", formatBytes(heap));

    setText(
        "detail-rssi",
        rssi !== undefined ? `${rssi} dBm` : "--"
    );

    setText("detail-uptime", uptime);
    setText("detail-clients", clients);
    setText("http-status", "Ativo");

    setText(
        "external-status",
        wifiConnected ? "Conectado" : "Não conectado"
    );

    setText(
        "detail-mqtt-status",
        mqttConnected ? "Conectado" : "Desconectado"
    );

    setText(
        "detail-last-update",
        new Date().toLocaleString("pt-BR")
    );

    // Sistema
    setText("system-device", device);
    setText("system-ip", ip);
    setText("system-mac", data.mac || "--");
    setText("system-heap", formatBytes(heap));
    setText("system-uptime", uptime);
}

// ==========================================
// 6. CONSULTAR TELEMETRIA
// ==========================================

async function refreshStatus() {

    try {
        const data = await apiRequest("/api/status");

        renderStatus(data);

        setConnection(true);

    } catch (error) {

        setConnection(false);

        console.warn(
            "Falha ao consultar dispositivo:",
            error.message
        );
    }
}

// ==========================================
// 7. NAVEGAÇÃO
// ==========================================

function navigate(page) {

    document.querySelectorAll(".page").forEach(element => {
        element.classList.toggle(
            "active",
            element.id === `page-${page}`
        );
    });

    document.querySelectorAll(".nav-link").forEach(element => {
        element.classList.toggle(
            "active",
            element.dataset.page === page
        );
    });

    const titles = {
        dashboard: "Painel de controle",
        wifi: "Configuração Wi-Fi",
        mqtt: "Configuração MQTT",
        telemetry: "Telemetria",
        system: "Sistema"
    };

    setText("page-title", titles[page] || "ESP Manager");

    $("sidebar")?.classList.remove("open");
    $("mobile-overlay")?.classList.remove("show");
}

document.querySelectorAll(".nav-link").forEach(button => {

    button.addEventListener("click", () => {
        navigate(button.dataset.page);
    });

});

document.querySelectorAll("[data-go]").forEach(button => {

    button.addEventListener("click", () => {
        navigate(button.dataset.go);
    });

});

// ==========================================
// 8. MENU RESPONSIVO
// ==========================================

$("menu-toggle")?.addEventListener("click", () => {

    $("sidebar")?.classList.toggle("open");

    $("mobile-overlay")?.classList.toggle("show");

});

$("mobile-overlay")?.addEventListener("click", () => {

    $("sidebar")?.classList.remove("open");

    $("mobile-overlay")?.classList.remove("show");

});

$("refresh-button")?.addEventListener(
    "click",
    refreshStatus
);

// ==========================================
// 9. MOSTRAR E OCULTAR SENHA
// ==========================================

document.querySelectorAll("[data-toggle]").forEach(button => {

    button.addEventListener("click", () => {

        const input = $(button.dataset.toggle);

        if (!input) return;

        input.type =
            input.type === "password"
                ? "text"
                : "password";

        button.textContent =
            input.type === "password"
                ? "Mostrar"
                : "Ocultar";

    });

});

// ==========================================
// 10. BUSCAR REDES WI-FI
// ==========================================

async function scanWifi() {

    const list = $("network-list");
    const scanButton = $("scan-wifi");

    if (!list || !scanButton) return;

    list.innerHTML =
        '<div class="empty-state">Pesquisando redes Wi-Fi...</div>';

    scanButton.disabled = true;

    try {

        const result = await apiRequest("/api/wifi/scan");

        const networks = Array.isArray(result)
            ? result
            : (result.networks || []);

        if (networks.length === 0) {

            list.innerHTML =
                '<div class="empty-state">Nenhuma rede encontrada.</div>';

            return;
        }

        list.replaceChildren();

        networks.sort((a, b) =>
            Number(b.rssi || -100) -
            Number(a.rssi || -100)
        );

        networks.forEach(network => {

            const row = document.createElement("button");

            row.type = "button";
            row.className = "network-row";

            const symbol = document.createElement("span");

            symbol.className = "network-symbol";
            symbol.textContent = "◉";

            const meta = document.createElement("span");

            meta.className = "network-meta";

            const name = document.createElement("strong");

            name.textContent =
                network.ssid || "(Rede sem nome)";

            const security = document.createElement("small");

            security.textContent =
                network.secure === false
                    ? "Rede aberta"
                    : "Rede protegida";

            meta.append(name, security);

            const signal = document.createElement("span");

            signal.className = "network-signal";

            signal.textContent =
                network.rssi !== undefined
                    ? `${network.rssi} dBm`
                    : "";

            row.append(symbol, meta, signal);

            row.addEventListener("click", () => {

                $("wifi-name").value = network.ssid || "";

                $("wifi-password")?.focus();

            });

            list.append(row);

        });

    } catch (error) {

        list.innerHTML =
            '<div class="empty-state">Não foi possível buscar redes. Verifique a API /api/wifi/scan.</div>';

        showToast(`Erro na busca Wi-Fi: ${error.message}`);

    } finally {

        scanButton.disabled = false;

    }
}

$("scan-wifi")?.addEventListener("click", scanWifi);

// ==========================================
// 11. CONFIGURAR WI-FI
// ==========================================

$("wifi-form")?.addEventListener("submit", async event => {

    event.preventDefault();

    const button = event.submitter;

    if (button) {
        button.disabled = true;
        button.textContent = "Enviando...";
    }

    const payload = {

        ssid: $("wifi-name").value.trim(),

        password: $("wifi-password").value

    };

    try {

        const result = await apiRequest(
            "/api/wifi/connect",
            {
                method: "POST",
                body: payload
            }
        );

        showToast(
            result.message || "Configuração Wi-Fi enviada."
        );

        setTimeout(refreshStatus, 1500);

    } catch (error) {

        showToast(
            `Falha ao configurar Wi-Fi: ${error.message}`
        );

    } finally {

        if (button) {
            button.disabled = false;
            button.textContent = "Salvar e conectar";
        }

    }

});

// ==========================================
// 12. CARREGAR CONFIGURAÇÃO MQTT
// ==========================================

async function loadMqttConfig() {

    try {

        const data = await apiRequest("/api/mqtt/config");

        $("mqtt-server").value = data.host || "";

        $("mqtt-port-input").value = data.port || 1883;

        $("mqtt-client").value = data.clientId || "";

        $("mqtt-user").value = data.username || "";

        $("mqtt-publish").value = data.publishTopic || "";

        $("mqtt-subscribe").value = data.subscribeTopic || "";

    } catch (error) {

        console.info(
            "Configuração MQTT indisponível:",
            error.message
        );

    }
}

// ==========================================
// 13. SALVAR CONFIGURAÇÃO MQTT
// ==========================================

$("mqtt-form")?.addEventListener("submit", async event => {

    event.preventDefault();

    const payload = {

        host: $("mqtt-server").value.trim(),

        port: Number($("mqtt-port-input").value),

        clientId: $("mqtt-client").value.trim(),

        username: $("mqtt-user").value.trim(),

        password: $("mqtt-password").value,

        publishTopic: $("mqtt-publish").value.trim(),

        subscribeTopic: $("mqtt-subscribe").value.trim()

    };

    try {

        const result = await apiRequest(
            "/api/mqtt/config",
            {
                method: "POST",
                body: payload
            }
        );

        showToast(
            result.message || "Configuração MQTT salva."
        );

        refreshStatus();

    } catch (error) {

        showToast(
            `Falha ao salvar MQTT: ${error.message}`
        );

    }

});

// ==========================================
// 14. TESTAR CONEXÃO MQTT
// ==========================================

$("test-mqtt")?.addEventListener("click", async () => {

    try {

        const result = await apiRequest(
            "/api/mqtt/test",
            {
                method: "POST",
                body: {}
            }
        );

        showToast(
            result.message ||
            (
                result.connected
                    ? "Broker conectado."
                    : "Não foi possível conectar ao broker."
            )
        );

    } catch (error) {

        showToast(
            `Teste MQTT indisponível: ${error.message}`
        );

    }

});

// ==========================================
// 15. REINICIAR DISPOSITIVO
// ==========================================

$("restart-device")?.addEventListener("click", async () => {

    const confirmed = confirm(
        "Deseja realmente reiniciar o dispositivo? A página ficará indisponível por alguns instantes."
    );

    if (!confirmed) return;

    try {

        const result = await apiRequest(
            "/api/system/restart",
            {
                method: "POST",
                body: {}
            }
        );

        showToast(
            result.message || "Comando de reinicialização enviado."
        );

    } catch (error) {

        showToast(
            `Não foi possível reiniciar: ${error.message}`
        );

    }

});

// ==========================================
// 16. INICIALIZAÇÃO
// ==========================================

refreshStatus();

loadMqttConfig();

// Atualização automática a cada 3 segundos
setInterval(refreshStatus, REFRESH_INTERVAL);
