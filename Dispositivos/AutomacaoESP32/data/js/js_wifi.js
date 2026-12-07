const API_URL = "http://192.168.100.45/api";

// ========================================
// BUSCAR REDES WI-FI
// ========================================

async function scanerWifi() {
  try {
    const response = await fetch(`${API_URL}/wifi/scan`);

    if (!response.ok) {
      throw new Error("Erro ao buscar redes Wi-Fi.");
    }

    return await response.json();
  } catch (error) {
    console.error("Erro na busca Wi-Fi:", error);
    return null;
  }
}

// ========================================
// CLASSIFICAR SINAL WI-FI
// ========================================

function qualidadeSinal(rssi) {
  if (rssi >= -50) return "Excelente";
  if (rssi >= -60) return "Muito bom";
  if (rssi >= -70) return "Bom";
  if (rssi >= -80) return "Regular";

  return "Fraco";
}

// ========================================
// IDENTIFICAR SEGURANÇA
// ========================================

function tipoSeguranca(encryption) {
  const tipos = {
    0: "Aberta",
    1: "WEP",
    2: "WPA",
    3: "WPA2",
    4: "WPA/WPA2",
    5: "WPA2 Enterprise",
    6: "WPA3",
    7: "WPA2/WPA3",
    8: "WAPI",
  };

  return tipos[encryption] ?? "Desconhecida";
}

// ========================================
// EXIBIR REDES NA TELA
// ========================================

function renderizarRedes(redes) {
  const networkList = document.getElementById("network-list");

  networkList.innerHTML = "";

  if (!redes || redes.length === 0) {
    networkList.innerHTML = `
            <div class="empty-state">
                Nenhuma rede Wi-Fi encontrada.
            </div>
        `;
    return;
  }

  redes.forEach((rede) => {
    const item = document.createElement("button");

    item.type = "button";
    item.className = "network-item";

    item.innerHTML = `
            <span class="network-info">
                <i data-lucide="wifi"></i>

                <span>
                    <strong class="network-name"></strong>
                    <small class="network-details"></small>
                </span>
            </span>

            <span class="network-signal">
                <strong>${rede.rssi} dBm</strong>
                <small>${qualidadeSinal(rede.rssi)}</small>
            </span>
        `;

    item.querySelector(".network-name").textContent = rede.ssid;

    item.querySelector(".network-details").textContent =
      `${tipoSeguranca(rede.encryption)} | Canal ${rede.channel}`;

    // Selecionar rede
    item.addEventListener("click", () => {
      const campoSSID = document.getElementById("wifi-name");

      campoSSID.value = rede.ssid;

      // Marca visualmente a rede selecionada
      document.querySelectorAll(".network-item").forEach((element) => {
        element.classList.remove("selected");
      });

      item.classList.add("selected");
    });

    networkList.appendChild(item);
  });

  // Atualiza os ícones Lucide
  if (window.lucide) {
    window.lucide.createIcons();
  }
}

// ========================================
// INICIALIZAR BUSCA DE REDES
// ========================================

export function executePegeWifiScan() {
  const btnAtualizar = document.getElementById("scan-wifi");

  if (!btnAtualizar) return;

  btnAtualizar.addEventListener("click", async () => {
    btnAtualizar.disabled = true;
    btnAtualizar.innerHTML = `
            <i data-lucide="loader-circle"></i>
            Procurando...
        `;

    if (window.lucide) {
      window.lucide.createIcons();
    }

    const resultado = await scanerWifi();

    if (resultado && resultado.success) {
      renderizarRedes(resultado.redes);
    } else {
      document.getElementById("network-list").innerHTML = `
                <div class="empty-state">
                    Não foi possível localizar as redes Wi-Fi.
                </div>
            `;
    }

    btnAtualizar.disabled = false;
    btnAtualizar.innerHTML = `
            <i data-lucide="refresh-cw"></i>
            Buscar redes
        `;

    if (window.lucide) {
      window.lucide.createIcons();
    }
  });
}

// ========================================
// CONECTAR À REDE SELECIONADA
// ========================================

export function executeWifiConnect() {
  const form = document.getElementById("wifi-form");

  if (!form) return;

  form.addEventListener("submit", async (event) => {
    event.preventDefault();

    const ssid = document.getElementById("wifi-name").value.trim();

    const password = document.getElementById("wifi-password").value;

    if (!ssid) {
      alert("Selecione ou informe uma rede Wi-Fi.");
      return;
    }

    try {
      const response = await fetch(`${API_URL}/wifi/config`, {
        method: "POST",

        headers: {
          "Content-Type": "application/json",
        },

        body: JSON.stringify({
          ssid,
          password,
        }),
      });

      const resultado = await response.json();

      if (!response.ok) {
        throw new Error(resultado.error || "Erro ao configurar Wi-Fi.");
      }

      alert(resultado.message || "Configuração enviada!");
    } catch (error) {
      console.error("Erro ao conectar:", error);

      alert(error.message);
    }
  });
}

async function atualizarRedeConectada(dados) {
    console.log("Dados de telemetria recebidos para atualização da rede conectada:", dados);
    // ap_active: false;
    // ap_clients: 0;
    // chip_revision: 3;
    // cpu_frequency_mhz: 240;
    // device: "ESP32-D0WD-V3";
    // flash_size: 4194304;
    // heap_free: 239612;
    // heap_minimum: 232864;
    // heap_size: 328836;
    // ip: "192.168.100.45";
    // uptime_seconds: 981;
    // wifi_connected: true;
    // wifi_rssi: -53;
    // wifi_ssid: "Ismailer Gregorio Oi Fibra 2.4G";

    const ssid = document.getElementById("connected-ssid");
    const ip = document.getElementById("connected-ip");
    const rssi = document.getElementById("connected-rssi");
    const qualidade = document.getElementById("connected-quality");
    const status = document.getElementById("wifi-connection-status");

    if (dados.wifi_connected) {
      ssid.textContent = dados.wifi_ssid || "Rede conectada";
      ip.textContent = `IP: ${dados.ip}`;
      rssi.textContent = `${dados.wifi_rssi} dBm`;
      qualidade.textContent = qualidadeSinal(dados.wifi_rssi);

      status.textContent = "Conectado";
      status.classList.add("online");
      status.classList.remove("offline");
    } else {
      ssid.textContent = "Nenhuma rede conectada";
      ip.textContent = "IP: --";
      rssi.textContent = "-- dBm";
      qualidade.textContent = "Sinal indisponível";

      status.textContent = dados.connecting ? "Conectando..." : "Desconectado";
      status.classList.remove("online");
      status.classList.add("offline");
    }
}

// ========================================
// INICIALIZAR TELA WI-FI
// ========================================

export function iniciarWifi(dadosWifi) {
  executePegeWifiScan();
  executeWifiConnect();
  atualizarRedeConectada(dadosWifi);
}
