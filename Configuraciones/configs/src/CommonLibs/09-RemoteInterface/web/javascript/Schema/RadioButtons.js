class RadioButtons {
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
        this.values = eval(values);
        this.valuesNames = eval(valuesNames);
        if (this.values.length != this.valuesNames.length) {
            console.error(`Check RadioButtons named "${this.name}" at the *.ric file. values and valuesNames length mismatch.`);
        }

        this.elementoRadioButtons = document.createElement("DIV");
        this.elementoRadioButtons.style.position = "absolute";
		this.elementoRadioButtons.style.left = `${this.posX}%`;
        this.elementoRadioButtons.style.top = `${this.posY}%`;
        this.elementoRadioButtons.style.zIndex = 1;
		//this.elementoRadioButtons.style.width = `${this.tamX}%`;
		//this.elementoRadioButtons.style.height = `${this.tamY}%`;
	}

	crearRadioButtons() {
        const divIntermedio = document.createElement("DIV");
        this.elementoRadioButtons.appendChild(divIntermedio);
        divIntermedio.style.position = "relative";
        divIntermedio.style.width = "100%";
        divIntermedio.style.height = "100%";

		const label = document.createElement("LABEL"); //etiqueta que describe los radio buttons
        divIntermedio.appendChild(label);
        label.style.position = "absolute";
        label.style.top = "-25px";
        label.style.left = "4px";
        label.innerHTML = this.name;
        
        const objetoRadioButtons = this;

        for (let i = 0; i < this.values.length; i++) {
            const radioButton = document.createElement("INPUT");
            divIntermedio.appendChild(radioButton);
            radioButton.type = "radio";
            radioButton.name = this.schemaName + this.id;
            radioButton.value = this.values[i];
            radioButton.id = this.schemaName + this.id + i;
            //radioButton.onchange = enviarComando(radioButton); //TODO!
            radioButton.style.verticalAlign = "middle";
            radioButton.addEventListener("change", 
                function() {
                    const comando = objetoRadioButtons.command;
                    let valor = radioButton.value; //true o false
                    valorComandos[comando] = valor;
                    if (objetoRadioButtons.onchangesend == true) { 
                        //enviamos ahora el comando con el contenido del input
                        const comandoControl = [ [comando, valor] ];
                        SendRemoteInterfaceControl(comandoControl);
                    }
                });

            const labelRadioButton = document.createElement("LABEL");
            divIntermedio.appendChild(labelRadioButton);
            labelRadioButton.setAttribute("for", this.schemaName + this.id + i);
            labelRadioButton.innerHTML = this.valuesNames[i];
            labelRadioButton.style.verticalAlign = "middle";
            labelRadioButton.style.marginLeft = "4px";

            if (i < this.values.length) {
                divIntermedio.appendChild(document.createElement("BR"));
            }
        }

        if (this.enabled) {
            this.activarRadioButtons();
        } else {
            this.desactivarRadioButtons();
        }

    }

    updateEnabled(enabled) {
		if (enabled != undefined) {
			if (enabled) {
				this.activarRadioButtons();
			} else {
				this.desactivarRadioButtons();
			}
		}
	}

    activarRadioButtons() {
        const labels = this.elementoRadioButtons.getElementsByTagName('LABEL');
        const radioButtons = this.elementoRadioButtons.getElementsByTagName('INPUT');
        for (let i = 0; i < radioButtons.length; i++) {
            labels[i+1].style.color = "#000";//nos saltamos el primer label, que es el titulo de RadioButton
            labels[i+1].style.cursor = "auto";
            radioButtons[i].removeAttribute("disabled");
            radioButtons[i].style.cursor = "auto";
        }
        labels[0].style.color = "#000";
	}

	desactivarRadioButtons() {
		const labels = this.elementoRadioButtons.getElementsByTagName('LABEL');
        const radioButtons = this.elementoRadioButtons.getElementsByTagName('INPUT');
        for (let i = 0; i < radioButtons.length; i++) {
            labels[i+1].style.color = "#777";//nos saltamos el primer label, que es el titulo de RadioButton
            labels[i+1].style.cursor = "not-allowed";
            radioButtons[i].disabled = "true";
            radioButtons[i].style.cursor = "not-allowed";
        }
        labels[0].style.color = "#777";
	}
}