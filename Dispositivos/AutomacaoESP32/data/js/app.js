import {iniciarContador,getDados} from "./js_verifcaConeccao.js";
import { MontInfoDecice ,MontTelemetria, MonitorWifi,MonitorMQTT,MonitorTelemetria} from "./js_panel.js";
import { obterDados } from "./data/obterDados.js";
import { carregarPagina } from "./Pages/carregaPage.js";
import {iniciarWifi} from "./js_wifi.js";
import {iniciarMqtt} from "./js_mqtt.js";
import {iniciarTelemetria } from "./js_telemetria.js";
import {iniciarSistema} from "./js_sytem.js"


await carregarPagina("./pages/wifi.html","page-wifi");
await carregarPagina("./pages/mqtt.html","page-mqtt");
await carregarPagina("./pages/telemetria.html","page-telemetry");
await carregarPagina("./pages/systen.html","page-system");

async function iniciarAplicacao() {

    await iniciarContador();
    const dados =  getDados();

    MontInfoDecice(dados.dispositivo);
    MontTelemetria(dados.telemetria);
    MonitorWifi(dados.telemetria, dados.wifi);
    MonitorMQTT(dados.mqtt);
    MonitorTelemetria(dados.telemetria);

    iniciarWifi(dados.telemetria);
    iniciarMqtt(dados.mqtt);
    iniciarTelemetria(dados.telemetria,dados.mqtt)
    iniciarSistema(dados.dispositivo)
}

iniciarAplicacao();


const btnAtualizar = document.getElementById("refresh-button");

btnAtualizar.addEventListener ("click", async () => {
    iniciarAplicacao();
});


// ==========================================
// 7. NAVEGAÇÃO
// ==========================================

function navigate(page) {
  document.querySelectorAll(".page").forEach((element) => {
    element.classList.toggle("active", element.id === `page-${page}`);
  });

  document.querySelectorAll(".nav-link").forEach((element) => {
    element.classList.toggle("active", element.dataset.page === page);
  });

  const titles = {
    dashboard: "Painel de controle",
    wifi: "Configuração Wi-Fi",
    mqtt: "Configuração MQTT",
    telemetry: "Telemetria",
    system: "Sistema",
  };

//   setText("page-title", titles[page] || "ESP Manager");

//   $("sidebar")?.classList.remove("open");
//   $("mobile-overlay")?.classList.remove("show");
}

document.querySelectorAll(".nav-link").forEach((button) => {
  button.addEventListener("click", () => {
    navigate(button.dataset.page);
  });
});

document.querySelectorAll("[data-go]").forEach((button) => {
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

$("refresh-button")?.addEventListener("click", refreshStatus);
