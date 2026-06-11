class Joystick {
    constructor (name, id, enabled, position, size, square, commandX, commandY) {
		this.name = name;
		this.id = id;
		this.enabled = enabled;
		const pos = eval(position); //ejecuta la string "[50, 50]"
		this.posX = pos[0];
		this.posY = pos[1];
		const tam = eval(size);
		this.tamX = tam[0];
		this.tamY = tam[1];
		this.square = square; //true: joystick cuadrado, false: joystick circular
		this.commandX = commandX; //comando que se enviará al servidor. equivalente a los comandos en Button, pero en este caso solo suponemos uno (por ahora)
		this.commandY = commandY;
		this.elementoJoystick = document.createElement("DIV");
		this.elementoJoystick.style.zIndex = 1;
		//this.elementoJoystick.id = this.id;
		this.cogerJoystick = false;
        valorComandos[this.commandX] = 0;
		valorComandos[this.commandY] = 0;

		//para habilitar/deshabilitar el joystick superpondremos un div que invalide los clicks
		this.elementoCancel = document.createElement("DIV");
		this.coords = []; //util para s
	}

	crearJoystick() {
		//tamaños de componentes en porcentajes de contenedor
		const joystickSize = 25;
		const joystickLimitSize = 50;
		const joystickCenter = 50;
		const radioMax = 12.5;
		const ladoCuadrado = radioMax;

		const labelName = document.createElement("DIV");
		labelName.innerHTML = this.name;
		labelName.style = `
			pointer-events: none;
			position: absolute;
			top: 1%;
			left: 1%;
			color: white;
			opacity: 0.8;
		`;

		const joystick = document.createElement("DIV");
		//joystick.id = "joystick" + this.id;
		joystick.style = `
			pointer-events: none;
			width: ${joystickSize}%;
			height: ${joystickSize}%; 
			background-color: #333;
			opacity: 0.5;
			position: absolute;
			top: ${joystickCenter-joystickSize/2}%;
			left: ${joystickCenter-joystickSize/2}%;
		`;
		this.square == false ? joystick.style.borderRadius = "50%" : joystick.style.borderRadius = "10%";

		const joystickLimit = document.createElement("DIV");
		//joystickLimit.id = "joystick-limit" + this.id;
		joystickLimit.style = `
			pointer-events: none;
			display: block;
			width: ${joystickLimitSize}%;
			height: ${joystickLimitSize}%;
			background-color: #aaa;
		`;
		this.square == false ? joystickLimit.style.borderRadius = "50%" : joystickLimit.style.borderRadius = "5%";


		const joystickArea = document.createElement("DIV");
		//joystickLimit.id = "joystick-area" + this.id;
		joystickArea.style = `
			width: 100%;
			height: 100%;
			background-color: #ccc;
			display: flex;
			justify-content: center;
			align-items: center;
			position: relative;
			cursor: grab; /* grabbing luego */
		`;

		joystickArea.appendChild(joystickLimit);
		joystickArea.appendChild(joystick);
		this.elementoJoystick.appendChild(joystickArea);
		this.elementoJoystick.appendChild(labelName);

		//estilo del div para habilitar/deshabilitar joystick
		this.elementoCancel.style = `
			width: 100%;
			height: 100%;
			background-color: #77777777;
			position:absolute;
			top: 0;
			left: 0;
			cursor: not-allowed;
		`;
		this.elementoJoystick.appendChild(this.elementoCancel);

		this.elementoJoystick.style.position = "absolute";
		this.elementoJoystick.style.left = `${this.posX}%`;
		this.elementoJoystick.style.top = `${this.posY}%`;
		//hacemos que el contenedor del joystick sea cuadrado
		this.elementoJoystick.style.width = `${this.tamX}%`;
		//this.elementoJoystick.style.height = `${this.tamX}%`; //ignoramos la altura del .ric por ahora. Vaya, la relacion de aspecto

		const objetoJoystick = this;

		//eventos del joystick...
		//solo se permiten eventos de raton si estamos en una pantalla no tactil
		if (!("ontouchstart" in document.documentElement)) {
			joystickArea.onmousemove = function (event) {
				if(event.buttons === 1) {
					joystick.classList.remove("retornoJoystick");
					const xPx = event.clientX - joystickArea.getBoundingClientRect().left;
					const yPx = event.clientY - joystickArea.getBoundingClientRect().top;
					const width = this.clientWidth;
					const height = this.clientHeight;
					//creamos sistema de coordenadas con origen en el centro de
					//joystick-area y dominio [-50,50]
					const x100 = xPx / width * 100 - 50;
					const y100 = yPx / height * 100 - 50;
	
					let joystickX, joystickY;
	
					if (objetoJoystick.square == false) {
						let radio = Math.sqrt(x100*x100 + y100*y100);
						const angulo = Math.atan2(y100, x100);
						if (radio > radioMax) {radio = radioMax;}
						joystickX = Math.cos(angulo) * radio;
						joystickY = Math.sin(angulo) * radio;
					} else { //this.square == true
						/* Metodo A con el cual el joystick cuadrado se comporta como el circular
						if (x100 > ladoCuadrado && x100*x100 > y100*y100) {
							//1er cuadrante
							joystickX = ladoCuadrado;
							joystickY = ladoCuadrado/x100 * y100;
						} else if (y100 < -ladoCuadrado && y100*y100 >= x100*x100) {
							//2º cuadrante
							joystickX = -ladoCuadrado/y100 * x100;
							joystickY = -ladoCuadrado;
						} else if (x100 < -ladoCuadrado && x100*x100 >= y100*y100) {
							//3er cuadrante
							joystickX = -ladoCuadrado;
							joystickY = -ladoCuadrado/x100 * y100;
						} else if (y100 > ladoCuadrado && y100*y100 >= x100*x100) {
							//4º cuadrante
							joystickX = ladoCuadrado/y100 * x100;
							joystickY = ladoCuadrado;
						} else {
							joystickX = x100;
							joystickY = y100;
						}
						*/
						// Metodo B con el cual se hace mas manejable para valores maximos
						joystickX = x100;
						joystickY = y100;
	
						if (x100 > ladoCuadrado) {joystickX = ladoCuadrado;} //1er cuadrante
						if (y100 < -ladoCuadrado) {joystickY = -ladoCuadrado;} //2º cuadrante
						if (x100 < -ladoCuadrado) {joystickX = -ladoCuadrado;} //3er cuadrante
						if (y100 > ladoCuadrado) {joystickY = ladoCuadrado;} //4º cuadrante
						
					}
	
					joystick.style.top = `${joystickY + joystickCenter - joystickSize/2}%`;
					joystick.style.left = `${joystickX + joystickCenter - joystickSize/2}%`;
	
					joystickArea.style.cursor = "grabbing";
					
					//normalizamos las coordenadas del joystick entre -1 y 1
					joystickX /= radioMax;
					joystickY /= radioMax;
					//mandamos los comandos...
					valorComandos[objetoJoystick.commandX] = joystickX;
					valorComandos[objetoJoystick.commandY] = joystickY;
					const comandosControl = [ [objetoJoystick.commandX, joystickX], [objetoJoystick.commandY, joystickY] ];
					SendRemoteInterfaceControl(comandosControl);
				}
			};
			
			joystickArea.onmousedown = function (event) {
				joystickArea.onmousemove(event);
			};
			
			joystickArea.onmouseup = function () {
				joystick.classList.add("retornoJoystick");
				//retornar joystick a su posicion original
				joystickArea.style.cursor = "grab";
				joystick.style.top = `${joystickCenter-joystickSize/2}%`;
				joystick.style.left = `${joystickCenter-joystickSize/2}%`;
	
				//mandamos los comandos...
				if (valorComandos[objetoJoystick.commandX] != 0 && valorComandos[objetoJoystick.commandY] != 0) {
					valorComandos[objetoJoystick.commandX] = 0;
					valorComandos[objetoJoystick.commandY] = 0;
					const comandosControl = [ [objetoJoystick.commandX, 0], [objetoJoystick.commandY, 0] ];
					SendRemoteInterfaceControl(comandosControl);
				}
			};
			
			joystickArea.onmouseout = function () {
				joystickArea.onmouseup();
			};
		}

		//////habilitando para pantallas tactiles//////
		//eventos del joystick...
		joystickArea.ontouchmove = function (event) {
			//console.log("ontouchmove");
			joystick.classList.remove("retornoJoystick");
			const xPx = event.touches[0].clientX - joystickArea.getBoundingClientRect().left;
			const yPx = event.touches[0].clientY - joystickArea.getBoundingClientRect().top;
			const width = this.clientWidth;
			const height = this.clientHeight;
			//creamos sistema de coordenadas con origen en el centro de
			//joystick-area y dominio [-50,50]
			const x100 = xPx / width * 100 - 50;
			const y100 = yPx / height * 100 - 50;

			let joystickX, joystickY;

			if (objetoJoystick.square == false) {
				let radio = Math.sqrt(x100*x100 + y100*y100);
				const angulo = Math.atan2(y100, x100);
				if (radio > radioMax) {radio = radioMax;}
				joystickX = Math.cos(angulo) * radio;
				joystickY = Math.sin(angulo) * radio;
			} else { //this.square == true
				joystickX = x100;
				joystickY = y100;

				if (x100 > ladoCuadrado) {joystickX = ladoCuadrado;} //1er cuadrante
				if (y100 < -ladoCuadrado) {joystickY = -ladoCuadrado;} //2º cuadrante
				if (x100 < -ladoCuadrado) {joystickX = -ladoCuadrado;} //3er cuadrante
				if (y100 > ladoCuadrado) {joystickY = ladoCuadrado;} //4º cuadrante
			}

			joystick.style.top = `${joystickY + joystickCenter - joystickSize/2}%`;
			joystick.style.left = `${joystickX + joystickCenter - joystickSize/2}%`;

			joystickArea.style.cursor = "grabbing";
			
			//normalizamos las coordenadas del joystick entre -1 y 1
			joystickX /= radioMax;
			joystickY /= radioMax;
			//mandamos los comandos...
			valorComandos[objetoJoystick.commandX] = joystickX;
			valorComandos[objetoJoystick.commandY] = joystickY;
			const comandosControl = [ [objetoJoystick.commandX, joystickX], [objetoJoystick.commandY, joystickY] ];
			SendRemoteInterfaceControl(comandosControl);
		};
		
		joystickArea.ontouchstart = function (event) {
			//console.log("ontouchstart");
			joystickArea.ontouchmove(event);
		};
		
		joystickArea.ontouchend = function () {
			//console.log("ontouchend");
			joystick.classList.add("retornoJoystick");
			//retornar joystick a su posicion original
			joystickArea.style.cursor = "grab";
			joystick.style.top = `${joystickCenter-joystickSize/2}%`;
			joystick.style.left = `${joystickCenter-joystickSize/2}%`;

			//mandamos los comandos...
			if (valorComandos[objetoJoystick.commandX] != 0 && valorComandos[objetoJoystick.commandY] != 0) {
				valorComandos[objetoJoystick.commandX] = 0;
				valorComandos[objetoJoystick.commandY] = 0;
				const comandosControl = [ [objetoJoystick.commandX, 0], [objetoJoystick.commandY, 0] ];
				SendRemoteInterfaceControl(comandosControl);
			}
		};
		
		
		joystickArea.ontouchcancel = function () {
			joystickArea.onmouseup();
		};

		if (this.enabled) {
			this.activarJoystick();
		} else {
			this.desactivarJoystick();
		}
		
	}

	updateEnabled(enabled) {
		if (enabled != undefined) {
			if (enabled) {
				this.activarJoystick();
			} else {
				this.desactivarJoystick();
			}
		}
	}

	activarJoystick() {
		this.elementoCancel.style.zIndex = "-2001";
	}

	desactivarJoystick() {
		//superponer un div en una z superior, y que sea medio transparente, cursor no allowed
		this.elementoCancel.style.zIndex = "2001";

		//revisar si el joystick esta moviendose
		//si no esta en su posicion original, se manda al origen y comandos XY 0, 0
		if(valorComandos[this.commandX] != 0 || valorComandos[this.commandY] != 0) {			
			this.elementoJoystick.getElementsByTagName("DIV")[0].ontouchcancel();
		}


	}
}

