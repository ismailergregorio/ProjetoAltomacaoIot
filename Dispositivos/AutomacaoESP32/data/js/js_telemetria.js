import { formatarUptime } from "./geralFunctions/Times.js";
import {
  formatarMemoria,
} from "./geralFunctions/FormateDadosMemory.js";


// ========================================
// MONTAR PÁGINA DE TELEMETRIA
// ========================================

export function  iniciarTelemetria(dados,dadosMqtt) {
  try {

    if (!dados) {
      console.error("Dados de telemetria indisponíveis.");
      return;
    }

    console.log("Telemetria recebida:", dados);

    // ========================================
    // INDICADORES
    // ========================================

    // Memória livre
    const memoriaFormatada = formatarMemoria(dados);

    const heapElement = document.getElementById("detail-heap");

    if (heapElement) {
      heapElement.innerText =
        `${memoriaFormatada.disponivelKB} KB`;
    }


    // Sinal Wi-Fi
    const rssiElement = document.getElementById("detail-rssi");

    const rssi = dados.wifi_rssi;

    if (rssiElement) {

      rssiElement.innerText =
        rssi !== undefined && rssi !== null
          ? `${rssi} dBm`
          : "N/A";

      if (rssi > -70) {
        rssiElement.style.color = "#16a34a";

      } else if (rssi > -80) {
        rssiElement.style.color = "#facc15";

      } else if (rssi > -90) {
        rssiElement.style.color = "#f97316";

      } else {
        rssiElement.style.color = "#dc2626";
      }
    }


    // Tempo ligado
    const uptimeElement = document.getElementById("detail-uptime");

    if (uptimeElement) {
      uptimeElement.innerText = formatarUptime(dados.uptime_seconds);
    }


    // Clientes conectados ao Access Point
    const clientsElement = document.getElementById("detail-clients");

    if (clientsElement) {
      clientsElement.innerText = dados.ap_clients ?? "0";
    }


    // ========================================
    // ESTADO DA COMUNICAÇÃO
    // ========================================

    // Servidor HTTP
    const httpStatus = document.getElementById("http-status");

    if (httpStatus) {
      httpStatus.innerText = "Online";
      httpStatus.style.color = "#16a34a";
    }


    // Wi-Fi externo
    const externalStatus = document.getElementById("external-status");

    if (externalStatus) {

      externalStatus.innerText = dados.wifi_connected
        ? "Conectado"
        : "Desconectado";

      externalStatus.style.color = dados.wifi_connected
        ? "#16a34a"
        : "#dc2626";
    }


    // MQTT
    const mqttStatus = document.getElementById("detail-mqtt-status");

    if (mqttStatus) {

      mqttStatus.innerText = dadosMqtt.connected
        ? "Conectado"
        : "Desconectado";

      mqttStatus.style.color = dadosMqtt.connected
        ? "#16a34a"
        : "#dc2626";
    }


    // Última atualização
    const lastUpdate = document.getElementById("detail-last-update");

    if (lastUpdate) {

      const dataHoraAtual = new Date();

      lastUpdate.innerText = dataHoraAtual.toLocaleString("pt-BR", {
        day: "2-digit",
        month: "2-digit",
        year: "numeric",
        hour: "2-digit",
        minute: "2-digit",
        second: "2-digit",
      });
    }

    return dados;

  } catch (error) {
    console.error("Erro ao montar telemetria:", error);
  }
}