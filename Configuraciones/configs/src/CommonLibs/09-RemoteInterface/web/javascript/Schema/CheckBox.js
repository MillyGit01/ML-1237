class CheckBox {
    constructor (name, id, enabled, position, size, onchangesend, command, checked) {
		this.name = name;
		this.id = id;
		this.enabled = enabled;
		const pos = eval(position); //ejecuta la string "[50, 50]"
		this.posX = pos[0];
		this.posY = pos[1];
		const tam = eval(size);
		this.tamX = tam[0];
		this.tamY = tam[1];
		this.onchangesend = onchangesend; //true: envía mensaje a servidor cuando cambia el valor seleccionado. false: el valor no se envia, se supone ligado a un boton
		this.command = command; //comando que se enviará al servidor. equivalente a los comandos en Button, pero en este caso solo suponemos uno (por ahora)
		this.checked = checked;
		this.elementoCheckBox = document.createElement("DIV");
		this.elementoCheckBox.style.zIndex = 1;

        valorComandos[this.command] = this.checked;
	}

	crearCheckBox() {
		const label = document.createElement("LABEL"); //etiqueta que describe el checkbox
        label.innerHTML = this.name;
        label.style.verticalAlign = "middle";
        label.setAttribute("for", this.schemaName + this.id);//for="checkbox_id"
        const checkbox = document.createElement("INPUT");
        checkbox.setAttribute("id", this.schemaName + this.id);
        checkbox.setAttribute("type", "checkbox");
        checkbox.style.verticalAlign = "middle";
        checkbox.style.marginRight = "4px";
        this.checked == true ? checkbox.checked = true : checkbox.checked = false;
		
		this.elementoCheckBox.appendChild(checkbox);
        this.elementoCheckBox.appendChild(label);

		const objetoCheckBox = this;
		checkbox.addEventListener("change", //se ejecuta cuando cambiamos el input
			function() {
				const comando = objetoCheckBox.command;
                let valor = checkbox.checked; //true o false
                valorComandos[comando] = valor;
                if (objetoCheckBox.onchangesend == true) { 
                    //enviamos ahora el comando con el contenido del input
                    const comandoControl = [ [comando, valor] ];
                    SendRemoteInterfaceControl(comandoControl);
                }
			});

		this.elementoCheckBox.style.position = "absolute";
		this.elementoCheckBox.style.left = `${this.posX}%`;
		this.elementoCheckBox.style.top = `${this.posY}%`;
		//this.elementoCheckBox.style.width = `${this.tamX}%`;
		//this.elementoCheckBox.style.height = `${this.tamY}%`;

		if (this.enabled) {
			this.activarCheckBox();
		} else {
			this.desactivarCheckBox();
		}
	}

	updateEnabled(enabled) {
		if (enabled != undefined) {
			if (enabled) {
				this.activarCheckBox();
			} else {
				this.desactivarCheckBox();
			}
		}
	}

    activarCheckBox() {
		const label = this.elementoCheckBox.getElementsByTagName('LABEL')[0];
		const checkbox = this.elementoCheckBox.getElementsByTagName('INPUT')[0];
		label.style.color = "#000";
		checkbox.removeAttribute("disabled");
		checkbox.style.cursor = "auto";
		label.style.cursor = "auto";
	}

	desactivarCheckBox() {
		const label = this.elementoCheckBox.getElementsByTagName('LABEL')[0];
		const checkbox = this.elementoCheckBox.getElementsByTagName('INPUT')[0];
		label.style.color = "#777";
		checkbox.disabled = "true";
		checkbox.style.cursor = "not-allowed";
		label.style.cursor = "not-allowed";
	}

	setChecked(state) {
        this.checked = state;
		const checkbox = this.elementoCheckBox.getElementsByTagName('INPUT')[0];
		this.checked == true ? checkbox.checked = true : checkbox.checked = false;
		checkbox.dispatchEvent(new Event('change'));

	}
}