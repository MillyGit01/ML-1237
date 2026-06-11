class SpinBox {
    constructor(name, id, enabled, position, size, onchangesend, command, range, step, initialValue) {
        this.name = name;
        this.id = id;
        this.enabled = enabled;
		const pos = eval(position); //ejecuta la string "[50, 50]"
		this.posX = pos[0];
		this.posY = pos[1];
		const tam = eval(size);
		this.tamX = tam[0];
		this.tamY = tam[1];
        this.onchangesend = onchangesend;//true: envía mensaje a servidor cuando cambia el valor seleccionado. false: el valor no se envia, se supone ligado a un boton
        this.command = command;
        const rango = eval(range);
        this.min = rango[0];
        this.max = rango[1];
        this.step = step;
        this.initialValue = initialValue;
        this.elementoSpinBox = document.createElement("DIV");

        this.elementoSpinBox.style.position = "absolute";
		this.elementoSpinBox.style.left = `${this.posX}%`;
		this.elementoSpinBox.style.top = `${this.posY}%`;
		this.elementoSpinBox.style.width = `${this.tamX}%`;
        this.elementoSpinBox.style.height = `${this.tamY}%`;
        this.elementoSpinBox.style.zIndex = 1;
    }

	crearSpinBox() {
        const divIntermedio = document.createElement("DIV");
        this.elementoSpinBox.appendChild(divIntermedio);
        divIntermedio.style.position = "relative";
        divIntermedio.style.width = "100%";
        divIntermedio.style.height = "100%";
     
        const label = document.createElement("LABEL"); //etiqueta que describe el input
        divIntermedio.appendChild(label);
        label.style.position = "absolute";
        label.style.top = "-25px";
        label.style.left = "4px";
        label.innerHTML = this.name;
        
        const spinBox = document.createElement("INPUT");
        divIntermedio.appendChild(spinBox);
        spinBox.classList.add("inputSchema");
        spinBox.title = this.name;
        spinBox.style.position = "absolute";
        spinBox.style.top = "0px";
        spinBox.style.width = "100%";
        spinBox.style.height = "100%";
        spinBox.setAttribute("type", "number");
        spinBox.setAttribute("min", this.min);
        spinBox.setAttribute("max", this.max);
        spinBox.setAttribute("step", this.step);
        spinBox.value = this.initialValue;
        valorComandos[this.command] = this.initialValue;

		const objetoSpinBox = this;
		spinBox.addEventListener("change", //se ejecuta cuando cambiamos el spinbox //con change solo se ejecuta si se le da a enter
			function() {
				const comando = objetoSpinBox.command;
				let valor = spinBox.value;
                if (valor > objetoSpinBox.max) {
                    valor = objetoSpinBox.max;
                } else if (valor < objetoSpinBox.min){
                    valor = objetoSpinBox.min;
                }
                if (valorComandos[comando] != valor) {
                    valorComandos[comando] = valor; //guardamos el valor del comando
                    if (objetoSpinBox.onchangesend == true) { 
                        //enviamos ahora el comando con el contenido del input
                        const comandoControl = [ [comando, valor] ];
                        SendRemoteInterfaceControl(comandoControl);
                    }
				}
            });

        if (this.enabled) {
            this.activarSpinBox();
        } else {
            this.desactivarSpinBox();
        }
    }

    updateEnabled(enabled) {
		if (enabled != undefined) {
			if (enabled) {
				this.activarSpinBox();
			} else {
				this.desactivarSpinBox();
			}
		}
	}
    
	activarSpinBox() {
		const label = this.elementoSpinBox.getElementsByTagName('LABEL')[0];
		const spinbox = this.elementoSpinBox.getElementsByTagName('INPUT')[0];
		label.style.color = "#000";
		spinbox.removeAttribute("disabled");
		spinbox.style.cursor = "auto";
	}

	desactivarSpinBox() {
		const label = this.elementoSpinBox.getElementsByTagName('LABEL')[0];
		const spinbox = this.elementoSpinBox.getElementsByTagName('INPUT')[0];
		label.style.color = "#777";
		spinbox.disabled = "true";
		spinbox.style.cursor = "not-allowed";
	}
}