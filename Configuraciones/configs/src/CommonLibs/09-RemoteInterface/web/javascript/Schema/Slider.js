class Slider {
    constructor(name, id, enabled, position, size, orientation, onchangesend, onreleasesend, command, range, step, initialValue) {
        this.name = name;
        this.id = id;
        this.enabled = enabled;
		const pos = eval(position); //ejecuta la string "[50, 50]"
		this.posX = pos[0];
		this.posY = pos[1];
		const tam = eval(size);
		this.tamX = tam[0];
        this.tamY = tam[1];
        this.orientation = orientation;
        this.onchangesend = onchangesend;//true: envía mensaje a servidor cuando cambia el valor seleccionado. false: el valor no se envia, se supone ligado a un boton
        this.onreleasesend = onreleasesend;//true: envía el valor del slider cuando se libera al servidor. false: el valor no se envia, se supone ligado a un boton
        this.command = command;
        const rango = eval(range);
        this.min = rango[0];
        this.max = rango[1];
        this.step = step;
        this.initialValue = initialValue;
        this.elementoSlider = document.createElement("DIV");

        this.elementoSlider.style.position = "absolute";
		this.elementoSlider.style.left = `${this.posX}%`;
		this.elementoSlider.style.top = `${this.posY}%`;
		this.elementoSlider.style.width = `${this.tamX}%`;
        this.elementoSlider.style.height = `${this.tamY}%`;
        this.elementoSlider.style.zIndex = 1;
    }

	crearSlider() {
        //this.elementoSlider.setAttribute("id", this.id);
        
        const divIntermedio = document.createElement("DIV");
        this.elementoSlider.appendChild(divIntermedio);
        divIntermedio.style.position = "relative";
        divIntermedio.style.width = "100%";
        divIntermedio.style.height = "100%";

        const label = document.createElement("LABEL"); //etiqueta que describe el input
        divIntermedio.appendChild(label);
        label.style.position = "absolute";
        label.style.top = "-25px";
        label.style.left = "4px";
        label.innerHTML = `${this.name}: ${this.initialValue}`;
        
        const slider = document.createElement("INPUT");
        divIntermedio.appendChild(slider);
        slider.style.position = "absolute";
        slider.style.top = "0px";
        slider.style.width = "100%";
        slider.style.height = "100%";
        slider.setAttribute("type", "range");
        slider.setAttribute("min", this.min);
        slider.setAttribute("max", this.max);
        slider.setAttribute("step", this.step);
        slider.value = this.initialValue;
        valorComandos[this.command] = this.initialValue;

		const objetoSlider = this;
		slider.addEventListener("change", //se ejecuta cuando liberamos el slider
			function() {
				const comando = objetoSlider.command;
				let valor = slider.value;
                if (valor > objetoSlider.max) {
                    valor = objetoSlider.max;
                } else if (valor < objetoSlider.min){
                    valor = objetoSlider.min;
                }
                if (valorComandos[comando] != valor) {
                    valorComandos[comando] = valor; //guardamos el valor del comando
                    if (objetoSlider.onreleasesend == true) { 
                        //enviamos ahora el comando con el contenido del input
                        const comandoControl = [ [comando, valor] ];
                        SendRemoteInterfaceControl(comandoControl);
                    }
				}

            });
        slider.addEventListener("input", //se ejecuta cuando cambia el slider
			function() {
                label.innerHTML = `${objetoSlider.name}: ${slider.value}`
				const comando = objetoSlider.command;
				let valor = slider.value;
                if (valor > objetoSlider.max) {
                    valor = objetoSlider.max;
                } else if (valor < objetoSlider.min){
                    valor = objetoSlider.min;
                }
                if (valorComandos[comando] != valor) {
                    valorComandos[comando] = valor; //guardamos el valor del comando
                    if (objetoSlider.onchangesend == true) { 
                        //enviamos ahora el comando con el contenido del input
                        const comandoControl = [ [comando, valor] ];
                        SendRemoteInterfaceControl(comandoControl);
                    }
				}

            });

        if (this.enabled) {
            this.activarSlider();
        } else {
            this.desactivarSlider();
        }
    }

    updateEnabled(enabled) {
		if (enabled != undefined) {
			if (enabled) {
				this.activarSlider();
			} else {
				this.desactivarSlider();
			}
		}
	}

    activarSlider() {
		const label = this.elementoSlider.getElementsByTagName('LABEL')[0];
		const slider = this.elementoSlider.getElementsByTagName('INPUT')[0];
		label.style.color = "#000";
		slider.removeAttribute("disabled");
		slider.style.cursor = "auto";
	}

	desactivarSlider() {
		const label = this.elementoSlider.getElementsByTagName('LABEL')[0];
		const slider = this.elementoSlider.getElementsByTagName('INPUT')[0];
		label.style.color = "#777";
		slider.disabled = "true";
		slider.style.cursor = "not-allowed";
	}

}