import { obterDados } from "./data/obterDados.js";

let tempoRestante = 60;
let dados = null;
let intervaloContador = null;

// Disponibiliza os dados para outros arquivos
export function getDados() {
    return dados;
}

// Atualiza o contador
export function atualizarContador() {

    const elemento = document.getElementById("nextUpdate");

    if (!elemento) return;

    const minutos = Math.floor(tempoRestante / 60);
    const segundos = tempoRestante % 60;

    elemento.textContent =
        `Próxima atualização: ${String(minutos).padStart(2, "0")}:${String(segundos).padStart(2, "0")}`;
}

// Inicializa o contador
export async function iniciarContador() {

    dados = await obterDados();

    atualizarContador();

    if (intervaloContador) return dados;

    intervaloContador = setInterval(async () => {

        tempoRestante--;

        if (tempoRestante <= 0) {

            try {
                dados = await obterDados();
            } catch (error) {
                console.error("Erro ao atualizar dados:", error);
            }

            tempoRestante = 60;
        }

        atualizarContador();

    }, 1000);

    return dados;
}