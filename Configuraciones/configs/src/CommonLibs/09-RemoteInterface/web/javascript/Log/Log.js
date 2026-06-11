class Log {
    constructor(name, length) {
		this.name = name;
		this.length = length;
		this.objetosRegister = [];
		this.elementoLog = document.getElementById(name);
		this.tablaVisor = document.createElement("DIV");
		this.tablaLog = document.createElement("TABLE");
		this.datetimeFromMsg = true; //deduce la fecha y hora de un nuevo log a partir del mensaje en xml. y lo muestra
		this.logsStored = []; //[ [datetime, status, cadena], ...]
    }

    enlazarConDiv() {
		this.elementoLog.style.display = "flex";
		this.elementoLog.style.flexDirection = "column";

		this.cabecera = document.createElement("DIV");
		this.elementoLog.appendChild(this.cabecera);
		this.cabecera.classList.add("w3-container");
		this.cabecera.classList.add("w3-center");
		this.cabecera.classList.add("w3-white");
		this.cabecera.style.position = "relative";
		this.cabecera.innerHTML = `<h5>${this.name}</h5>`;

		this.elementoLog.appendChild(this.tablaVisor);
		this.tablaVisor.style.display = "flex";
		this.tablaVisor.style.flexDirection = "column";
		this.tablaVisor.style.flex = 1;
		this.tablaVisor.style.overflow = "auto";

		this.tablaVisor.appendChild(this.tablaLog);
		this.tablaLog.classList.add("w3-table-all");
		this.tablaLog.style.borderLeft = "none";
		this.tablaLog.style.borderRight = "none";

		//dibujar un boton que nos permita descargar los logs en formato CSV
		this.botonCSV = document.createElement("BUTTON");
		this.cabecera.appendChild(this.botonCSV);
		this.botonCSV.classList.add("w3-button");
		this.botonCSV.title = traductor.GetText('message-save-log');
		this.botonCSV.style.position = "absolute";
		this.botonCSV.style.top = "4px";
		this.botonCSV.style.left = "4px";
		this.botonCSV.innerHTML = `&#128190;`;//en blanco y negro: &#128427; `<i class="fa fa-save"></i>`;
		this.botonCSV.disabled = "true";
		const objetoLog = this;
		this.botonCSV.onclick = function () { //descargamos el CSV de lo que haya...
			objetoLog.logsStored.unshift(["datetime", "type", "log"]); //le metemos titulos de cabecera al csv
			const csvContent = "data:text/csv;charset=utf-8," + objetoLog.logsStored.map(e => e.join("\t")).join("\n");
			objetoLog.logsStored.shift();
			const encodedUri = encodeURI(csvContent);
			const link = document.createElement("a"); //crea un elemento para poder descargar con el nombre...
			link.setAttribute("href", encodedUri);
			link.setAttribute("download", `${objetoLog.name}.csv`);
			document.body.appendChild(link);
			link.click(); 
			link.parentNode.removeChild(link);
		};
	}
	
	asociarRegistro(objetoRegister) {
		this.objetosRegister.push(objetoRegister);
	}

    nuevoLog(stringLog, type, datetime) {
		this.botonCSV.removeAttribute("disabled");//liberamos el boton de guardar logs en csv
		const fila = document.createElement("TR");
		this.tablaLog.prepend(fila);

		let tipo;
		if (type == "error") {
			fila.classList.add("w3-red");
			tipo = traductor.GetText('message-log-error');
		} else if (type == "warning") {
			fila.classList.add("w3-yellow");
			tipo = traductor.GetText('message-log-warning');
		} else {
			tipo = traductor.GetText('message-log-status');
		}

		fila.innerHTML = `<td style="width:1%;white-space:nowrap;">${datetime}</td> <td style="width:1%;white-space:nowrap;">${tipo}</td> <td style="white-space:nowrap;">${stringLog}</td>`;

		this.logsStored.push([datetime, type, stringLog]);

		const numeroElementos = this.tablaLog.childElementCount;
		if (numeroElementos > this.length) {
			this.tablaLog.removeChild(this.tablaLog.childNodes[this.tablaLog.childElementCount-1]);
			this.logsStored.shift();
		}
	}
	
	updateName(newName) {
		this.name = newName;
		this.cabecera.innerHTML = `<h5>${this.name}</h5>`;
	}

	clearContainer() {
		this.elementoLog.innerHTML = "";
		this.enlazarConDiv();
	}
}

function enlazarLogs(xmlDoc)
{
	const logsXML = xmlDoc.getElementsByTagName("Log");
	for (let i = 0; i < logsXML.length; i++) {
		const idLog = logsXML[i].getAttribute("id");
		const nameLog = logsXML[i].getAttribute("name");
		const lengthLog = logsXML[i].getAttribute("length");
		const objetoLog = new Log(nameLog, lengthLog);
		objetoLog.id = idLog;
        
		const registrosLog = logsXML[i].getElementsByTagName("Register");
		for(let j = 0; j < registrosLog.length; j++) {
			const idRegister = registrosLog[j].getAttribute("id");
			const typeRegister = registrosLog[j].getAttribute("type").toLowerCase();
			let showDialogRegister = registrosLog[j].getAttribute("showDialog");
			showDialogRegister != null ? showDialogRegister = showDialogRegister.toLowerCase() == 'true' : showDialogRegister = false;
			//const colorRegister = ParseColor(registrosLog[j].getAttribute("color"));
			const objetoRegister = new Register(idRegister, typeRegister);
			objetoLog.asociarRegistro(objetoRegister);
			if (showDialogRegister == true && typeRegister == "error") {modalError.asociarRegistro(objetoRegister);}
			if (showDialogRegister == true && typeRegister == "warning") {modalWarning.asociarRegistro(objetoRegister);}
			if (showDialogRegister == true && typeRegister == "status") {modalStatus.asociarRegistro(objetoRegister);}
        }
        
		objetosLog.push(objetoLog);
		objetoLog.enlazarConDiv();
	}
}
