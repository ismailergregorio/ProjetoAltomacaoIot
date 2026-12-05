export async function buscarDados() {
  const response = await fetch("http://192.168.100.45/api/device/info");

  if (!response.ok) {
    throw new Error("Erro ao consultar API");
  }

  return await response.json();
}

export async function buscarTelemetria() {
  const response = await fetch("http://192.168.100.45/api/telemetry");

  if (!response.ok) {
    throw new Error("Erro ao consultar API");
  }

  return await response.json();
}

export async function buscarWifi() {
  const response = await fetch("http://192.168.100.45/api/wifi/status");

  if (!response.ok) {
    throw new Error("Erro ao consultar API");
  }
  return await response.json();
}

export async function buscarMQTT() {
  const response = await fetch("http://192.168.100.45/api/mqtt/config");
  if (!response.ok) {
    throw new Error("Erro ao consultar API");
  }
  return await response.json();
}
