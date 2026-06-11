class Input {
	constructor (name, id, enabled, position, size, onchangesend, command, type) {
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
		this.type = type;
		this.elementoInput = document.createElement("DIV");

		this.elementoInput.style.position = "absolute";
		this.elementoInput.style.left = `${this.posX}%`;
		this.elementoInput.style.top = `${this.posY}%`;
		this.elementoInput.style.width = `${this.tamX}%`;
		this.elementoInput.style.height = `${this.tamY}%`;
	}

	crearInput() {
		const divIntermedio = document.createElement("DIV");
		this.elementoInput.appendChild(divIntermedio);
		divIntermedio.style.position = "relative";
		divIntermedio.style.width = "100%";
		divIntermedio.style.height = "100%";

		const label = document.createElement("LABEL"); //etiqueta que describe el input
		divIntermedio.appendChild(label);
		label.style.position = "absolute";
		label.style.top = "-25px";
		label.style.left = "4px";
		label.innerHTML = this.name;

		const input = document.createElement("INPUT");
		divIntermedio.appendChild(input);
		input.style.position = "absolute";
		input.style.top = "0px";
		input.style.width = "100%";
		input.style.height = "100%";
		input.title = this.name;
		input.setAttribute("type", this.type); //text, int, uint, real
		input.setAttribute("placeholder", this.name); //placeholder con el mismo valor que la etiqueta, quizas sea innecesario, no esta mal tenerlo
		input.classList.add("inputSchema");

		const etiquetaValidacion = document.createElement("DIV");
		divIntermedio.appendChild(etiquetaValidacion);
		etiquetaValidacion.style.position = "absolute";
		etiquetaValidacion.style.top = "100%"; //lo forzamos a que aparezca debajo de input
		etiquetaValidacion.style.width = "100%"; //limitamos el ancho
		etiquetaValidacion.style.margin = "0px";
		etiquetaValidacion.style.backgroundColor = "rgb(220, 20, 60";
		etiquetaValidacion.style.textAlign = "center";
		etiquetaValidacion.style.display = "none";
		etiquetaValidacion.style.zIndex = "100";
		//etiquetaValidacion.setAttribute("id", "etiquetaValidacion" + this.id);

		const objetoInput = this;
		input.addEventListener("keyup", //se ejecuta cuando cambiamos el input //con change solo se ejecuta si se le da a enter
			function() {
				const comando = objetoInput.command;
				let valor = input.value;

				let valorValido = true; //comprobamos que el input es adecuado según su type
				if (objetoInput.type == "int" && valor.match(/^-?\d*$/g) == null) {
					valorValido = false;
					input.style.color = "red";
					etiquetaValidacion.style.display = "block";
					etiquetaValidacion.innerHTML = `<strong class="inputWrong" style="margin:0;padding:2px;color:white;">${traductor.GetText('message-input-invalid-int')}</strong>`;
				} else if (objetoInput.type == "uint" && valor.match(/^\d*$/g) == null) {
					valorValido = false;
					input.style.color = "red";
					etiquetaValidacion.style.display = "block";
					etiquetaValidacion.innerHTML = `<strong class="inputWrong" style="margin:0;padding:2px;color:white;">${traductor.GetText('message-input-invalid-uint')}</strong>`;
				} else if (objetoInput.type == "real" && valor.match(/^-?\.?[0-9]+$/g) == null && valor.match(/^-?[0-9]+\.?[0-9]*$/g) == null) {
					valorValido = false;
					if (valor != ".") {
						input.style.color = "red";
						etiquetaValidacion.style.display = "block";
						etiquetaValidacion.innerHTML = `<strong class="inputWrong" style="margin:0;padding:2px;color:white;">${traductor.GetText('message-input-invalid-real')}</strong>`;	
					} else {
						input.style.color = "black";
						etiquetaValidacion.style.display = "none";
					}
				}

				if (valorValido == true) {
					etiquetaValidacion.style.display = "none";
					input.style.color = "black";
					if (objetoInput.type == "real") {valor = parseFloat(valor);}
					if (valorComandos[comando] != valor || valor == 0) {
						valorComandos[comando] = valor; //guardamos el valor del comando
						if (objetoInput.onchangesend == true) { 
							//enviamos ahora el comando con el contenido del input
							const comandoControl = [ [comando, valor] ];
							SendRemoteInterfaceControl(comandoControl);
						}
					}
				}

				if (valor == "" || valor == "-" || valor == "-.") {
					valorComandos[comando] = 0;
					input.style.color = "black";
					etiquetaValidacion.style.display = "none";
				}
			});

		if (this.enabled) {
			this.activarInput();
		} else {
			this.desactivarInput();
		}
	}

	updateEnabled(enabled) {
		if (enabled != undefined) {
			if (enabled) {
				this.activarInput();
			} else {
				this.desactivarInput();
			}
		}
	}

	activarInput() {
		const label = this.elementoInput.getElementsByTagName('LABEL')[0];
		const input = this.elementoInput.getElementsByTagName('INPUT')[0];
		label.style.color = "#000";
		input.removeAttribute("disabled");
		input.style.cursor = "auto";
	}

	desactivarInput() {
		const label = this.elementoInput.getElementsByTagName('LABEL')[0];
		const input = this.elementoInput.getElementsByTagName('INPUT')[0];
		label.style.color = "#777";
		input.disabled = "true";
		input.style.cursor = "not-allowed";
	}

	setContent(content) {
		const input = this.elementoInput.getElementsByTagName('DIV')[0].getElementsByTagName('INPUT')[0];
		input.value = content;
		input.dispatchEvent(new Event('keyup'));
	}

}