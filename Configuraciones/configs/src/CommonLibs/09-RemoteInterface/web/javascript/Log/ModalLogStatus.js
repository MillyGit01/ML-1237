class ModalLogStatus {
    constructor() {
        this.objetosRegistro = [];
        this.id = "modalStatus";
        this.length = 100; //el modal solo muestra las ultimas 100 notificaciones
        this.modalStatus = document.createElement("DIV");
        document.body.appendChild(this.modalStatus); //visible en cualquier pestaña
        this.modalStatus.id = this.id;
        this.modalStatus.classList.add("w3-modal");
        this.modalStatus.style.zIndex = "1008"; //debería tener un z-index más bajo que el modal de advertencia, y superior al modebar de las graficas de plotly (1001)

        const modalContentStatus = document.createElement("DIV");
        this.modalStatus.appendChild(modalContentStatus);
        modalContentStatus.classList.add("w3-modal-content");
        modalContentStatus.classList.add("w3-card-4");

        const headerStatus = document.createElement("HEADER");
        modalContentStatus.appendChild(headerStatus);
        headerStatus.classList.add("w3-container");
        headerStatus.classList.add("w3-green");
        headerStatus.innerHTML = `
            <span onclick="document.getElementById('${this.id}').style.display='none'" class="w3-button w3-display-topright">&times;</span>
            <h2>${traductor.GetText('message-log-status')}</h2>
        `;

        const contentStatus = document.createElement("DIV");
        modalContentStatus.appendChild(contentStatus);
        contentStatus.classList.add("w3-container");

        this.tablaStatus = document.createElement("TABLE");
        modalContentStatus.appendChild(this.tablaStatus);
        this.tablaStatus.classList.add("w3-table-all");
        this.tablaStatus.style.borderTop = "none";
        this.tablaStatus.style.borderLeft = "none";
        this.tablaStatus.style.borderRight = "none";
    }

    asociarRegistro(registro) {
        for (let i = 0; i < this.objetosRegistro.length; i++) {
            if (this.objetosRegistro[i].id == registro.id) {
                return; //si ya lo tenemos, no asociamos el registro...
            }
        }
        this.objetosRegistro.push(registro);
    }

    nuevoStatus(datetime, status) {
        const filaStatus = document.createElement("TR");
        this.tablaStatus.prepend(filaStatus);
        filaStatus.innerHTML = `
            <td style="width:1%;white-space:nowrap;">${datetime}</td>
            <td style="width:1%;white-space:nowrap;">${traductor.GetText('message-log-status')}</td>
            <td>${status}</td>
            <td>
                <button class="w3-button w3-green" onclick="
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

        this.modalStatus.style.display = "block";

        const numeroElementos = this.tablaStatus.childElementCount;
		if (numeroElementos > this.length) {
			this.tablaStatus.removeChild(this.tablaStatus.childNodes[this.tablaStatus.childElementCount-1]);
		}
    }
}