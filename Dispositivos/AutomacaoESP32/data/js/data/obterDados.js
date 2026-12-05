import { buscarDados } from "./data.js";
import { buscarTelemetria } from "./data.js";
import { buscarWifi } from "./data.js";
import { buscarMQTT } from "./data.js";

export async function obterDados() {

    try {

        const [dispositivo, telemetria, wifi, mqtt] = await Promise.all([
            buscarDados(),
            buscarTelemetria(),
            buscarWifi(),
            buscarMQTT()
        ]);
        console.log("Dados obtidos com sucesso:", { 
            dispositivo,
            telemetria,
            wifi,
            mqtt });

        return {
            dispositivo,
            telemetria,
            wifi,
            mqtt
        };

    } catch (error) {

        console.error("Erro ao obter dados:", error);

        return null;
    }
}