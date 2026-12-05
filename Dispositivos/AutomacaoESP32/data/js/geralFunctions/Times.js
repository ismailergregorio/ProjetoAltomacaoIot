export function formatarUptime(segundos) {

    const dias = Math.floor(segundos / 86400);
    const horas = Math.floor((segundos % 86400) / 3600);
    const minutos = Math.floor((segundos % 3600) / 60);
    const segundosRestantes = Math.floor(segundos % 60);

    return `${dias}d ${horas}h ${minutos}min ${segundosRestantes}s`;
}