class ComboBox {
	constructor (name, id, enabled, position, size, onchangesend, command, values, valuesNames) {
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
		this.values = eval(values);//lo que se envia al servidor
		this.valuesNames = eval(valuesNames);//lo que se muestra en cliente para seleccionar opcion
        if (this.values.length != this.valuesNames.length) {
            console.error(`Check ComboBox named "${this.name}" at the *.ric file. values and valuesNames length mismatch.`);
        }
		this.elementoComboBox = document.createElement("DIV");

		this.elementoComboBox.style.position = "absolute";
		this.elementoComboBox.style.left = `${this.posX}%`;
		this.elementoComboBox.style.top = `${this.posY}%`;
		this.elementoComboBox.style.width = `${this.tamX}%`;
		this.elementoComboBox.style.height = `${this.tamY}%`;

		this.comboBoxSelect = document.createElement("SELECT");

	}

	crearComboBox() {
		//this.elementoComboBox.setAttribute("id", this.id);
		const divIntermedio = document.createElement("DIV");
		this.elementoComboBox.appendChild(divIntermedio);
		divIntermedio.style.position = "relative";
		divIntermedio.style.width = "100%";
		divIntermedio.style.height = "100%";

		const label = document.createElement("LABEL");
		divIntermedio.appendChild(label);
		label.style.position = "absolute";
		label.style.top = "-25px";
		label.style.left = "4px";
		label.innerHTML = this.name;

		divIntermedio.appendChild(this.comboBoxSelect);
		this.comboBoxSelect.style.position = "absolute";
		this.comboBoxSelect.style.top = "0px";
		this.comboBoxSelect.style.width = "100%";
		this.comboBoxSelect.style.height = "100%";

		const objetoComboBox = this;
		this.comboBoxSelect.addEventListener("change", //se ejecuta cuando seleccionamos una opcion
			function() {
				const comando = objetoComboBox.command;
				const valor = objetoComboBox.comboBoxSelect.value;
				valorComandos[comando] = valor;
				if (objetoComboBox.onchangesend == true) { //enviamos ahora el comando con la seleccion del comboBox
					const comandoControl = [ [comando, valor] ];
					SendRemoteInterfaceControl(comandoControl);
				}
			});

		this.updateItems();
		this.updateEnabled(this.enabled);
	}

	selectIndex(index) {
		if (index != undefined) {
			this.comboBoxSelect.selectedIndex = index;
			const comando = this.command;
			const valor = this.comboBoxSelect.value;
			valorComandos[comando] = valor;
		}
	}

	updateEnabled(enabled) {
		if (enabled != undefined) {
			if (enabled) {
				this.activarComboBox();
			} else {
				this.desactivarComboBox();
			}
		}
	}
	
	activarComboBox() {
		const label = this.elementoComboBox.getElementsByTagName('LABEL')[0];
		label.style.color = "#000";
		this.comboBoxSelect.removeAttribute("disabled");
		this.comboBoxSelect.style.cursor = "auto";
	}

	desactivarComboBox() {
		const label = this.elementoComboBox.getElementsByTagName('LABEL')[0];
		label.style.color = "#777";
		this.comboBoxSelect.disabled = "true";
		this.comboBoxSelect.style.cursor = "not-allowed";
	}
	/*
	updateItems(valuesNames, values) {
		if (valuesNames != undefined && values != undefined) {
			this.valuesNames = eval(valuesNames);
			this.values = eval(values);
			this.updateItems();
		}
	}
	*/
	updateItems() {
		if (arguments.length == 2) {
			// Chapucilla temporal porque parece que no me sobrecarga...
			this.valuesNames = eval(arguments[0]);
			this.values = eval(arguments[1]);
		}
		if (this.valuesNames && this.values) {
			let html = [];
			for (let i = 0; i < this.values.length; i++) {
				html.push(`<option value="${this.values[i]}">${this.valuesNames[i]}</option>`);
			}
			html = html.join('');
			this.comboBoxSelect.innerHTML = html;
		}
		if (this.onchangesend == false) {
			// Actualizamos el valor de comandos
			const comando = this.command;
			const valor = this.comboBoxSelect.value;
			valorComandos[comando] = valor;
		}
	}
}
