class ModalLogWarning {
    constructor() {
        this.objetosRegistro = [];
        this.id = "modalWarning";
        this.length = 100; //el modal solo muestra las ultimas 100 notificaciones
        this.modalWarning = document.createElement("DIV");
        document.body.appendChild(this.modalWarning); //visible en cualquier pestaña
        this.modalWarning.id = this.id;
        this.modalWarning.classList.add("w3-modal");
        this.modalWarning.style.zIndex = "1009"; //debería tener un z-index más bajo que el modal de error, y superior al modebar de las graficas de plotly (1001)

        const modalContentWarning = document.createElement("DIV");
        this.modalWarning.appendChild(modalContentWarning);
        modalContentWarning.classList.add("w3-modal-content");
        modalContentWarning.classList.add("w3-card-4");

        const headerWarning = document.createElement("HEADER");
        modalContentWarning.appendChild(headerWarning);
        headerWarning.classList.add("w3-container");
        headerWarning.classList.add("w3-yellow");
        headerWarning.innerHTML = `
            <span onclick="document.getElementById('${this.id}').style.display='none'" class="w3-button w3-display-topright">&times;</span>
            <h2>${traductor.GetText('message-log-warning')}</h2>
        `;

        const contentWarning = document.createElement("DIV");
        modalContentWarning.appendChild(contentWarning);
        contentWarning.classList.add("w3-container");

        this.tablaWarnings = document.createElement("TABLE");
        modalContentWarning.appendChild(this.tablaWarnings);
        this.tablaWarnings.classList.add("w3-table-all");
        this.tablaWarnings.style.borderTop = "none";
        this.tablaWarnings.style.borderLeft = "none";
        this.tablaWarnings.style.borderRight = "none";
    }

    asociarRegistro(registro) {
        for (let i = 0; i < this.objetosRegistro.length; i++) {
            if (this.objetosRegistro[i].id == registro.id) {
                return; //si ya lo tenemos, no asociamos el registro...
            }
        }
        this.objetosRegistro.push(registro);
    }

    nuevoWarning(datetime, warning) {
        const filaWarning = document.createElement("TR");
        this.tablaWarnings.prepend(filaWarning);
        filaWarning.innerHTML = `
            <td style="width:1%;white-space:nowrap;">${datetime}</td>
            <td style="width:1%;white-space:nowrap;">${traductor.GetText('message-log-warning')}</td>
            <td>${warning}</td>
            <td>
                <button class="w3-button w3-yellow" onclick="
                    const fila = this.parentNode.parentNode;
                    const tabla = fila.parentNode;
                    const modal = tabla.parentNode.parentNode;
                    fila.parentNode.removeChild(fila);
                    if (tabla.childElementCount == 0) {
                        modal.style.display = 'none';
                    }
                ">
                    OK
                </button>
            </td>
        `;

        this.modalWarning.style.display = "block";

        const numeroElementos = this.tablaWarnings.childElementCount;
		if (numeroElementos > this.length) {
			this.tablaWarnings.removeChild(this.tablaWarnings.childNodes[this.tablaWarnings.childElementCount-1]);
		}
    }
}