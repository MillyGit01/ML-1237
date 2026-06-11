class Button {
	constructor (nombreButton, idButton, enabledButton, posicionButton, tamañoButton, onclicksend, onreleasesend, critic) {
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
		this.critic = critic;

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

		this.enabled = enabledButton;
		this.elementoBoton = document.createElement("BUTTON");
		this.elementoBoton.style.zIndex = 1;
		//he de distinguir entre boton izquierdo y derecho...
		const objetoBoton = this;

		this.elementoBoton.addEventListener("mousedown", //onclicksend
			function(event) {
				if (event.button == 0) { //si se pulsa el boton izquierdo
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
				const comandos = objetoBoton.onreleasesend; //["comando1", "comando2", "comando3", ... ]
				const comandosConValores = []; //[ ["comando1", 123], ["comando2", 456], ["comando3", 789], ... ]
				const comandosValido = !(comandos[0] == "" && comandos.length == 1);
				if(objetoBoton.enabled && event.button == 0 && comandosValido) { //si está activo y es el botón izquierdo
					let boolEnviar = false;
					if(objetoBoton.critic) {
						boolEnviar = confirm(traductor.GetText('message-confirm-button'));
					} else {
						boolEnviar = true;
					}
					if (boolEnviar) {
						// Se le asigna a cada comando del boton un numero aleatorio para enviar al servidor, esto sería provisional
						for (let i = 0; i < comandos.length; i++) {
							const nuevoComandoConValor = [comandos[i], valorComandos[comandos[i]]];
							comandosConValores.push(nuevoComandoConValor);
						}
						SendRemoteInterfaceControl(comandosConValores);
					}
				}
			});

	}//fin constructor

	crearBoton() {
		this.elementoBoton.style.cursor = "pointer";
		this.elementoBoton.style.position = "absolute";
		this.elementoBoton.style.left = `${this.posX}%`;
		this.elementoBoton.style.top = `${this.posY}%`;
		this.elementoBoton.style.width = `${this.tamX}%`;
        this.elementoBoton.style.height = `${this.tamY}%`;
		this.elementoBoton.innerHTML = this.name;

		if (this.enabled) {
			this.activarButton();
		} else {
			this.desactivarButton();
		}
	}
	
	updateEnabled(enabled) {
		if (enabled != undefined) {
			if (enabled) {
				this.activarButton();
			} else {
				this.desactivarButton();
			}
		}
	}

	desactivarButton() {
        this.enabled = false;
        /*
		this.elementoBoton.style.opacity = "0.0";
		this.elementoBotonPressed.style.opacity = "0.0";
        this.elementoBotonPressed.style.cursor = "not-allowed";
        */
		this.elementoBoton.style.cursor = "not-allowed";
        this.elementoBoton.disabled = "true";
	}
	activarButton() {
        this.enabled = true;
        /*
		this.elementoBoton.style.opacity = "1.0";
		this.elementoBotonPressed.style.opacity = "1.0";
        this.elementoBotonPressed.style.cursor = "pointer";
        */
		this.elementoBoton.style.cursor = "pointer";
        this.elementoBoton.removeAttribute("disabled");
	}	
}
