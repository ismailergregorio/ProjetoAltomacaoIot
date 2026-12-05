export async function carregarPagina(pagina, id) {

    const conteudo = document.getElementById(id);

    if (!conteudo) {
        console.error(`Elemento ${id} não encontrado.`);
        return;
    }

    try {
        const response = await fetch(pagina);

        if (!response.ok) {
            throw new Error(`Erro HTTP: ${response.status}`);
        }

        conteudo.innerHTML = await response.text();

        // Atualiza os ícones Lucide
        if (window.lucide) {
            window.lucide.createIcons();
        }

    } catch (error) {
        console.error("Erro ao carregar página:", error);
        conteudo.innerHTML = "<p>Erro ao carregar conteúdo.</p>";
    }
}