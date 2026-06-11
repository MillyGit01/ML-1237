class ModalLogError {
    constructor() {
        this.objetosRegistro = [];
        this.id = "modalError";
        this.length = 100; //el modal solo muestra las ultimas 100 notificaciones
        this.modalError = document.createElement("DIV");
        document.body.appendChild(this.modalError); //visible en cualquier pestaña
        this.modalError.id = this.id;
        this.modalError.classList.add("w3-modal");
        this.modalError.style.zIndex = "1010"; //debería tener un z-index más alto que el modal de advertencia, y que el modebar de las graficas de plotly (1001)

        const modalContentError = document.createElement("DIV");
        this.modalError.appendChild(modalContentError);
        modalContentError.classList.add("w3-modal-content");
        modalContentError.classList.add("w3-card-4");

        const headerError = document.createElement("HEADER");
        modalContentError.appendChild(headerError);
        headerError.classList.add("w3-container");
        headerError.classList.add("w3-red");
        headerError.innerHTML = `
            <span onclick="document.getElementById('${this.id}').style.display='none'; document.title='DSIplus Remote Interface'" class="w3-button w3-display-topright">&times;</span>
            <h2>${traductor.GetText('message-log-error')}</h2>
        `;

        const contentError = document.createElement("DIV");
        modalContentError.appendChild(contentError);
        contentError.classList.add("w3-container");

        this.tablaErrores = document.createElement("TABLE");
        modalContentError.appendChild(this.tablaErrores);
        this.tablaErrores.classList.add("w3-table-all");
        this.tablaErrores.style.borderTop = "none";
        this.tablaErrores.style.borderLeft = "none";
        this.tablaErrores.style.borderRight = "none";
    }

    asociarRegistro(registro) {
        for (let i = 0; i < this.objetosRegistro.length; i++) {
            if (this.objetosRegistro[i].id == registro.id) {
                return; //si ya lo tenemos, no asociamos el registro...
            }
        }
        this.objetosRegistro.push(registro);
    }

    nuevoError(datetime, error) {
        document.title = "DSIplus Remote Interface (Error)";
        const filaError = document.createElement("TR");
        this.tablaErrores.prepend(filaError);
        filaError.innerHTML = `
            <td style="width:1%;white-space:nowrap;">${datetime}</td>
            <td style="width:1%;white-space:nowrap;">${traductor.GetText('message-log-error')}</td>
            <td>${error}</td>
            <td>
                <button class="w3-button w3-red" onclick="
                    const fila = this.parentNode.parentNode;
                    const tabla = fila.parentNode;
                    const modal = tabla.parentNode.parentNode;
                    fila.parentNode.removeChild(fila);
                    if (tabla.childElementCount == 0) {
                        modal.style.display = 'none';
                        document.title = 'DSIplus Remote Interface';
                    }
                ">
                    OK
                </button>
            </td>
        `;

        this.modalError.style.display = "block";

        const numeroElementos = this.tablaErrores.childElementCount;
		if (numeroElementos > this.length) {
			this.tablaErrores.removeChild(this.tablaErrores.childNodes[this.tablaErrores.childElementCount-1]);
		}
    }
}