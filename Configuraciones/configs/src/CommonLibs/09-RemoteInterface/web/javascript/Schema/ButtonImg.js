class ButtonImg {
	constructor (nombreButton, idButton, enabledButton, posicionButton, tamañoButton, onclicksend, onreleasesend, img_released, img_pressed, img_disabled) {
		this.name = nombreButton;
		this.id = idButton;
		const pos = eval(posicionButton); //ejecuta la string "[50, 50]"
		this.posX = pos[0];
		this.posY = pos[1];
		const tam = eval(tamañoButton);
		this.tamX = tam[0];
		this.tamY = tam[1];

		this.onclicksend = onclicksend.split(",");
		this.onreleasesend = onreleasesend.split(",");

		for (let i = 0; i < this.onclicksend.length; i++) {
			const comando = this.onclicksend[i].trim();
			this.onclicksend[i] = comando; //el objeto button se queda con su array de comandos
			if (comando.length > 0) {
				valorComandos[comando] = ''; //el objeto global valorComandos se apunta el comando
			}
		}
		for (let i = 0; i < this.onreleasesend.length; i++) {
			const comando = this.onreleasesend[i].trim();
			this.onreleasesend[i] = comando; //el objeto button se queda con su array de comandos
			if (comando.length > 0) {
				valorComandos[comando] = ''; //el objeto global valorComandos se apunta el comando
			}
		}

		this.img_released = img_released;
		this.img_pressed = img_pressed;
		this.img_disabled = img_disabled;
		this.enabled = enabledButton;
		this.elementoBoton = document.createElement("DIV");

		//he de distinguir entre boton izquierdo y derecho...
		const objetoBoton = this;
//TODO: prevenir al boton de enviar comandos indefinidos o vacios...
		this.elementoBoton.addEventListener("mousedown", //onclicksend
			function(event) {
				if (event.button == 0) { //si se pulsa el boton izquierdo
					this.style.opacity = "0.0";
					const comandos = objetoBoton.onclicksend; //["comando1", "comando2", "comando3", ... ]
					const comandosConValores = []; //[ ["comando1", 123], ["comando2", 456], ["comando3", 789], ... ]
					const comandosValido = !(comandos[0] == "" && comandos.length == 1);
					if(objetoBoton.enabled && comandosValido) {
						//se le asigna a cada comando del boton un numero aleatorio para enviar al servidor, esto sería provisional
						for (let i = 0; i < comandos.length; i++) {
							const nuevoComandoConValor = [comandos[i], valorComandos[comandos[i]]];
							comandosConValores.push(nuevoComandoConValor);
						}
						SendRemoteInterfaceControl(comandosConValores);
					}
				}
			});

		this.elementoBoton.addEventListener("click", //onreleasesend
			function(event) {
				if(objetoBoton.enabled) {this.style.opacity = "1.0";}
				const comandos = objetoBoton.onreleasesend; //["comando1", "comando2", "comando3", ... ]
				const comandosConValores = []; //[ ["comando1", 123], ["comando2", 456], ["comando3", 789], ... ]
				const comandosValido = !(comandos[0] == "" && comandos.length == 1);
				if(objetoBoton.enabled && event.button == 0 && comandosValido) { //si está activo y es el botón izquierdo
					//se le asigna a cada comando del boton un numero aleatorio para enviar al servidor, esto sería provisional
					for (let i = 0; i < comandos.length; i++) {
						const nuevoComandoConValor = [comandos[i], valorComandos[comandos[i]]];
						comandosConValores.push(nuevoComandoConValor);
					}
					SendRemoteInterfaceControl(comandosConValores);
				}
			});

		this.elementoBoton.addEventListener("mouseover", 
			function() {
				this.classList.add("w3-card");
			});

		this.elementoBoton.addEventListener("mouseout", 
			function() {
				this.classList.remove("w3-card");
				if(objetoBoton.enabled) {this.style.opacity = "1.0";}
			});

		this.elementoBotonPressed = document.createElement("DIV");
		this.elementoBotonDisabled = document.createElement("DIV");


	}//fin constructor

	crearBoton() {
		//this.elementoBoton.style.backgroundImage = `url(${this.img_disabled})`;
		//this.elementoBoton.style.backgroundImage = `url(${this.img_pressed})`; 
		this.elementoBoton.style.backgroundImage = `url("${this.img_released}")`;
		this.elementoBoton.style.backgroundSize = "100% 100%";
		this.elementoBoton.style.cursor = "pointer";
		this.elementoBoton.style.position = "absolute";
		this.elementoBoton.style.left = `${this.posX}%`;
		this.elementoBoton.style.top = `${this.posY}%`;
		this.elementoBoton.style.width = `${this.tamX}%`;
		this.elementoBoton.style.height = `${this.tamY}%`;
		this.elementoBoton.style.zIndex = 3;

		this.crearBotonPressed();
		this.crearBotonDisabled();

		if (this.enabled) {
			this.activarButtonImg();
		} else {
			this.desactivarButtonImg();
		}
	}

	crearBotonPressed() {
		this.elementoBotonPressed.style.backgroundImage = `url("${this.img_pressed}")`;
		this.elementoBotonPressed.style.backgroundSize = "100% 100%";
		this.elementoBotonPressed.style.cursor = "pointer";
		this.elementoBotonPressed.style.position = "absolute";
		this.elementoBotonPressed.style.left = `${this.posX}%`;
		this.elementoBotonPressed.style.top = `${this.posY}%`;
		this.elementoBotonPressed.style.width = `${this.tamX}%`;
		this.elementoBotonPressed.style.height = `${this.tamY}%`;
		this.elementoBotonPressed.style.zIndex = 2;
	}
	crearBotonDisabled() {
		this.elementoBotonDisabled.style.backgroundImage = `url("${this.img_disabled}")`;
		this.elementoBotonDisabled.style.backgroundSize = "100% 100%";
		this.elementoBotonDisabled.style.cursor = "not-allowed";
		this.elementoBotonDisabled.style.position = "absolute";
		this.elementoBotonDisabled.style.left = `${this.posX}%`;
		this.elementoBotonDisabled.style.top = `${this.posY}%`;
		this.elementoBotonDisabled.style.width = `${this.tamX}%`;
		this.elementoBotonDisabled.style.height = `${this.tamY}%`;
		this.elementoBotonDisabled.style.zIndex = 1;
	}

	updateEnabled(enabled) {
		if (enabled != undefined) {
			if (enabled) {
				this.activarButtonImg();
			} else {
				this.desactivarButtonImg();
			}
		}
	}
	
	desactivarButtonImg() {
		this.enabled = false;
		this.elementoBoton.style.opacity = "0.0";
		this.elementoBotonPressed.style.opacity = "0.0";
		this.elementoBoton.style.cursor = "not-allowed";
		this.elementoBotonPressed.style.cursor = "not-allowed";
	}
	activarButtonImg() {
		this.enabled = true;
		this.elementoBoton.style.opacity = "1.0";
		this.elementoBotonPressed.style.opacity = "1.0";
		this.elementoBoton.style.cursor = "pointer";
		this.elementoBotonPressed.style.cursor = "pointer";
	}	
}
