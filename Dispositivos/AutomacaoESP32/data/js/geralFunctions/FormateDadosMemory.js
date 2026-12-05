export function formatarMemoria(dados) {

    const total = dados.heap_size;
    const livre = dados.heap_free;

    const livrePercentual = (livre / total) * 100;
    const ocupadaPercentual = 100 - livrePercentual;

    return {
        ocupada: ocupadaPercentual.toFixed(1),
        livre: livrePercentual.toFixed(1),
        disponivelKB: (livre / 1024).toFixed(1),
        totalKB: (total / 1024).toFixed(1)
    };
}

export function atualizarHeap(dados) {

    const total = dados.heap_size;
    const livre = dados.heap_free;

    const ocupada = ((total - livre) / total) * 100;

    const barra = document.getElementById("heap-bar");

    barra.style.width = `${ocupada}%`;

    // Altera a cor conforme o consumo
    if (ocupada >= 80) {
        barra.style.background = "#ef4444";
    } 
    else if (ocupada >= 60) {
        barra.style.background = "#f59e0b";
    } 
    else {
        barra.style.background = "#16a34a";
    }
}