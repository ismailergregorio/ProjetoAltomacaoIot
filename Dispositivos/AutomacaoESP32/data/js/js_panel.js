import { formatarUptime } from "./geralFunctions/Times.js";
import {
  formatarMemoria,
  atualizarHeap,
} from "./geralFunctions/FormateDadosMemory.js";

export async function MontInfoDecice(dados) {
  try {
    document.getElementById("side-device-name").textContent = dados.device_name;
    document.getElementById("side-device-id").textContent = dados.device_id;

    const statusElement = document.getElementById("side-dot");

    if (dados) {
      statusElement.style.backgroundColor = "#16a34a";
    }

    const elemento = document.getElementById("connection-pill");
    const texto = elemento.querySelector("span");
    const icone = elemento.querySelector("i");
    if (!dados) {
      texto.textContent = "Offline";
      elemento.classList.add("offline");
    } else {
      texto.textContent = "Online";
      elemento.classList.remove("offline");
      elemento.style.background = "#e9f9ef";
      texto.style.color = "#16a34a";
      icone.style.background = "#16a34a";
    }

    return dados;
  } catch (error) {
    console.error("Erro:", error);
  }
}

export async function MontTelemetria(dados) {
  try {
    const memoriaFormatada = formatarMemoria(dados);
    console.log("Dados de telemetria recebidos:", dados);

    const telemetriaDevice = document.getElementById("metric-device");
    telemetriaDevice.innerText = dados.device;

    const telemetriaUptime_seconds = document.getElementById("metric-uptime");
    telemetriaUptime_seconds.innerText = formatarUptime(dados.uptime_seconds);

    const telemetriaMomoryFree = document.getElementById("metric-heap");
    telemetriaMomoryFree.innerText = `${memoriaFormatada.livre} % (${memoriaFormatada.disponivelKB} KB)`;

    const telemetriaMemoryTotal = document.getElementById("heap-detail");
    telemetriaMemoryTotal.innerText = `${memoriaFormatada.totalKB} KB`;

    atualizarHeap(dados);

    const telmetriaAp_Client = document.getElementById("metric-clients");
    telmetriaAp_Client.innerText = dados.ap_clients;

    return dados;
  } catch (error) {
    console.error("Erro:", error);
  }
}

export function MonitorWifi(dadosTelemetria, dadosWifi) {
  try {
    const stadoWifi = document.getElementById("wifi-state");
    stadoWifi.textContent = dadosWifi.connected ? "Conectado" : "Desconectado";
    stadoWifi.style.color = dadosWifi.connected ? "#16a34a" : "#dc2626";
    stadoWifi.style.background = dadosWifi.connected ? "#e9f9ef" : "#fee2e2";

    const mode_Conect = document.getElementById("wifi-mode");
    mode_Conect.textContent = dadosTelemetria.ap_active
      ? "Access Point"
      : "Acess Station";

    const ssidElement = document.getElementById("wifi-ssid");
    ssidElement.textContent = dadosTelemetria.wifi_ssid || "N/A";

    const endercoIpElement = document.getElementById("wifi-ip");
    endercoIpElement.textContent = dadosTelemetria.ip || "N/A";

    const rssiElement = document.getElementById("wifi-rssi");
    rssiElement.textContent = dadosTelemetria.wifi_rssi
      ? `${dadosTelemetria.wifi_rssi} dBm`
      : "N/A";
    const rssi = dadosTelemetria.wifi_rssi;

    if (rssi > -70) {
      rssiElement.style.color = "#16a34a"; // Verde
    } else if (rssi > -80) {
      rssiElement.style.color = "#facc15"; // Amarelo
    } else if (rssi > -90) {
      rssiElement.style.color = "#f97316"; // Laranja
    } else {
      rssiElement.style.color = "#dc2626"; // Vermelho
    }
  } catch (error) {
    console.error("Erro ao monitorar Wi-Fi:", error);
  }
}

export function MonitorMQTT(dados) {
  try {
    const estadoMQTT = document.getElementById("mqtt-state");
    estadoMQTT.textContent = dados.connected ? "Conectado" : "Desconectado";
    estadoMQTT.style.color = dados.connected ? "#16a34a" : "#dc2626";
    estadoMQTT.style.background = dados.connected ? "#e9f9ef" : "#fee2e2";

    const broker = document.getElementById("mqtt-host");
    broker.textContent = dados.broker_address || "N/A";

    const port = document.getElementById("mqtt-port");
    port.textContent = dados.port || "N/A";

    const topco_pub = document.getElementById("mqtt-pub");
    topco_pub.textContent = dados.status_topic || "N/A";

    const topico_sub = document.getElementById("mqtt-sub");
    topico_sub.textContent = dados.command_topic || "N/A";
  } catch (error) {
    console.error("Erro ao monitorar MQTT:", error);
  }
}

export function MonitorTelemetria(dados) {
  try {
    const telemetriaRssi = document.getElementById("telemetry-rssi");
    telemetriaRssi.innerText = dados.wifi_rssi;

    const rssi = dados.wifi_rssi;
    const bar_rrsi = document.getElementById("rssi-bar");

    if (rssi > -70) {
      telemetriaRssi.style.color = "#16a34a"; // Verde
      bar_rrsi.style.width = dados.wifi_rssi + 100 + "%"; // Ajuste da largura da barra
      bar_rrsi.style.backgroundColor = "#16a34a"; // Verde
    } else if (rssi > -80) {
      telemetriaRssi.style.color = "#facc15"; // Amarelo
      bar_rrsi.style.width = dados.wifi_rssi + 100 + "%"; // Ajuste da largura da barra
      bar_rrsi.style.backgroundColor = "#facc15"; // Amarelo
    } else if (rssi > -90) {
      telemetriaRssi.style.color = "#f97316"; // Laranja
      bar_rrsi.style.width = dados.wifi_rssi + 100 + "%"; // Ajuste da largura da barra
      bar_rrsi.style.backgroundColor = "#f97316"; // Laranja
    } else {
      telemetriaRssi.style.color = "#dc2626"; // Vermelho
      bar_rrsi.style.width = dados.wifi_rssi + 100 + "%"; // Ajuste da largura da barra
      bar_rrsi.style.backgroundColor = "#dc2626"; // Vermelho
    }

    const memoriaFormatada = formatarMemoria(dados);
    const telemetriaHeap_free = document.getElementById("telemetry-heap");
    telemetriaHeap_free.innerText = memoriaFormatada.livre + " %";

    const telemetriaHeap_total = document.getElementById("telemetry-uptime");
    telemetriaHeap_total.innerText = formatarUptime(dados.uptime_seconds);

    const umltima_leitura = document.getElementById("last-update");
    const dataHoraAtual = new Date();
    const dataFormatada = dataHoraAtual.toLocaleString("pt-BR", {
      day: "2-digit",
      month: "2-digit",
      year: "numeric",
      hour: "2-digit",
      minute: "2-digit",
      second: "2-digit",
    });
    umltima_leitura.innerText = dataFormatada;

  } catch (error) {
    console.error("Erro ao monitorar telemetria:", error);
  }
}
