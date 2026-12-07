import { formatarUptime } from "./geralFunctions/Times.js";

export async function iniciarSistema(dados) {

        // Plataforma
        document.getElementById("system-device").textContent =
            dados.platform || "--";

        // IP do Access Point
        document.getElementById("system-ip").textContent =
            dados.ap_ip || "--";

        // Endereço MAC
        document.getElementById("system-mac").textContent =
            dados.mac_address || "--";

        // Memória livre
        document.getElementById("system-heap").textContent =
            dados.free_heap_kb != null
                ? `${dados.free_heap_kb} KB`
                : "--";

        // Tempo ligado
        document.getElementById("system-uptime").textContent =
            dados.uptime_seconds != null
                ? formatarUptime(dados.uptime_seconds)
                : "--";

        return dados;
}
