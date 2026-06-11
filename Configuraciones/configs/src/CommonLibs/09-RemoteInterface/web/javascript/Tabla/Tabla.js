class Tabla {
	constructor(name, rolling, length, transpose = false, lifo = true) {
		this.name = name;
		this.rolling = rolling;
		this.length = length;
		this.transpose = transpose;
		this.lifo = lifo;
		this.datetimeColumna = new Columna("Datetime", "datetime" + name, length); //indica la fecha de cada medida en y. Debería ir a la par
		this.columnasObj = [];
		this.layout = {
			title: name,
			margin: {
				l: 20,
				r: 20,
				t: 48,
				b: 10,
			}
		};
		this.nombreColumnasCabecera = [];
		this.valores = [];
		this.data = [];
		this.elementoTabla = document.getElementById(name);

		this.tablaCabecera = document.createElement("TABLE"); //tabla de cabecera para tabla no traspuesta
		this.filaCabecera = undefined; //tambien se mete como incognito en tabla no traspuesta
		this.cuerpoNoTraspuesta = document.createElement("TABLE");//TBODY
		this.cuerpoTabla = document.createElement("DIV"); //aqui van las filas con los datos
		this.botonCSV = document.createElement("BUTTON");
		this.dobleContenedor = document.createElement("DIV"); //util para traspuestas
	}

	enlazarConDiv() { //Dibuja la cabecera de la tabla... Por ahora sin transponer
		//dibujamos primero el titulo
		this.contenedorTitulo = document.createElement("DIV");
		this.contenedorTitulo.classList.add("w3-container");
		this.contenedorTitulo.classList.add("w3-center");
		this.contenedorTitulo.classList.add("w3-white");
		this.contenedorTitulo.classList.add("titulo-traspuesta");
		this.contenedorTitulo.style.position = "relative";
		this.contenedorTitulo.innerHTML = `<h5>${this.name}</h5>`;
		this.elementoTabla.appendChild(this.contenedorTitulo);

		//metemos en el titulo un boton que nos permita descargar los logs en formato CSV
		this.contenedorTitulo.appendChild(this.botonCSV);
		this.botonCSV.classList.add("w3-button");
		this.botonCSV.title = traductor.GetText('message-save-table');
		this.botonCSV.style.position = "absolute";
		this.botonCSV.style.top = "4px";
		this.botonCSV.style.left = "4px";
		this.botonCSV.innerHTML = `&#128190;`;//en blanco y negro: &#128427; <i class="fa fa-save"></i>
		this.botonCSV.disabled = "true";
		const objetoTabla = this;
		this.botonCSV.onclick = function () { //descargamos el CSV de lo que haya...
			const csvArreglo = [];
			const titulosColumna = [];
			titulosColumna.push("Datetime Received");
			for (let i = 0; i < objetoTabla.columnasObj.length; i++) {
				titulosColumna.push(`${objetoTabla.columnasObj[i].name} [${objetoTabla.columnasObj[i].units}]`);
			}
			csvArreglo.push(titulosColumna);
			for (let i = 0; i < objetoTabla.columnasObj[0].y.length; i++) {
				const fila = [];
				fila.push(objetoTabla.datetimeColumna.y[i]);
				for (let j = 0; j < objetoTabla.columnasObj.length; j++) {
					fila.push(objetoTabla.columnasObj[j].y[i]);
				}
				csvArreglo.push(fila);
			}
			const csvContent = "data:text/csv;charset=utf-8," + csvArreglo.map(e => e.join("\t")).join("\n");
			const encodedUri = encodeURI(csvContent);
			const link = document.createElement("a"); //crea un elemento para poder descargar con el nombre...
			link.setAttribute("href", encodedUri);
			link.setAttribute("download", `${objetoTabla.name}.csv`);
			document.body.appendChild(link);
			link.click(); 
			link.parentNode.removeChild(link);
		};

		//si la tabla es traspuesta la dibujamos de otra forma
		if (this.transpose == true) {
			this.enlazarConDivTraspuesta();
			return;
		}

		this.elementoTabla.style.display = "flex";
		this.elementoTabla.style.flexDirection = "column";


		const contenedorTabla = document.createElement("DIV"); //contenedor para tabla no traspuesta
		contenedorTabla.style.display = "flex";
		contenedorTabla.style.flexDirection = "column";
		contenedorTabla.style.flex = 1;
		contenedorTabla.style.overflow = "auto";
		this.elementoTabla.appendChild(contenedorTabla);

		//probando una tabla para cabecera y otra para el cuerpo
		//tablaCabecera = document.createElement("TABLE");
		contenedorTabla.appendChild(this.tablaCabecera);
		this.tablaCabecera.classList.add("w3-table-all");
		this.tablaCabecera.style.borderTop = "none";//"1px solid rgb(221, 221, 221)";
		this.tablaCabecera.style.borderLeft = "none";
		this.tablaCabecera.style.borderRight = "none";
		this.tablaCabecera.style.whiteSpace = "nowrap";
		this.tablaCabecera.style.position = "sticky";
		this.tablaCabecera.style.zIndex = "1";
		this.tablaCabecera.style.top = 0;

		const cabecera = document.createElement("THEAD");
		this.tablaCabecera.appendChild(cabecera);
		
		const filaCabecera = document.createElement("TR");
		cabecera.appendChild(filaCabecera);
		filaCabecera.style.borderBottom = "1px solid #eee";

		for (let i = 0; i < this.nombreColumnasCabecera.length; i++) {
			const celdaCabecera = document.createElement("TH");
			celdaCabecera.style.backgroundColor = "white";
			celdaCabecera.style.borderBottom = "1px solid #eee";
			if (this.columnasObj[i].hidden) {
				celdaCabecera.style.display = "none";
			}
			if (this.columnasObj[i].units != '-') {
				celdaCabecera.innerHTML = `${this.columnasObj[i].name} [${this.columnasObj[i].units}]`;//this.nombreColumnasCabecera[i];
			} else {
				celdaCabecera.innerHTML = this.columnasObj[i].name;
			}

				//hover sobre celda y da informacion sobre valor nominal, tolerancia inferior y superior
				//si no se dispone del valor nominal, no se muestra
			if (this.columnasObj[i].nominalValue != undefined && this.columnasObj[i].units != "-") {
				celdaCabecera.classList.add("w3-hover-grey");
				celdaCabecera.title = 
`${this.columnasObj[i].name}:
	${traductor.GetText('message-data-title-tol-min')}: ${this.columnasObj[i].toleranciaMin} ${this.columnasObj[i].units}
	${traductor.GetText('message-data-title-nominal')}: ${this.columnasObj[i].nominalValue} ${this.columnasObj[i].units}
	${traductor.GetText('message-data-title-tol-max')}: ${this.columnasObj[i].toleranciaMax} ${this.columnasObj[i].units}
`;
			} else if (this.columnasObj[i].toleranciaMin != undefined && this.columnasObj[i].units != "-"){
				celdaCabecera.classList.add("w3-hover-grey");
				celdaCabecera.title = 
`${this.columnasObj[i].name}:
	${traductor.GetText('message-data-title-tol-min')}: ${this.columnasObj[i].toleranciaMin} ${this.columnasObj[i].units}
	${traductor.GetText('message-data-title-tol-max')}: ${this.columnasObj[i].toleranciaMax} ${this.columnasObj[i].units}
`;
			}
			

			filaCabecera.appendChild(celdaCabecera);
		}


		this.filaCabecera = filaCabecera.cloneNode(true);

		this.filaCabecera.style.lineHeight = "0px"; //y la oculto
		this.filaCabecera.style.paddingTop = "0px";
		this.filaCabecera.style.paddingBottom = "0px";
		this.filaCabecera.style.visibility = "hidden";
		this.filaCabecera.style.border = "none";
		for (let i = 0; i < this.filaCabecera.childElementCount; i++) {
			const celdaFantasma = this.filaCabecera.childNodes[i];
			celdaFantasma.style.paddingTop = "0px";
			celdaFantasma.style.paddingBottom = "0px";
			celdaFantasma.style.border = "none";

		}

		contenedorTabla.appendChild(this.cuerpoNoTraspuesta);
		this.cuerpoNoTraspuesta.classList.add("w3-table-all");
		this.cuerpoNoTraspuesta.style.whiteSpace = "nowrap";
	}

	
	enlazarConDivTraspuesta() { //dibuja la cabecera de la tabla, traspuesta
		this.elementoTabla.style.height = "100%";

		const altoFila = (100/this.nombreColumnasCabecera.length) + "%";

		this.elementoTabla.style.display = "flex";
		this.elementoTabla.style.flexDirection = "column";

		const contenedorCuerpo = document.createElement("DIV");
		this.elementoTabla.appendChild(contenedorCuerpo);
		contenedorCuerpo.classList.add("cuerpoTabla");
		contenedorCuerpo.style.flex = 1; //miguel, contenedorCuerpo.style.flex = 1;
		contenedorCuerpo.style.overflow = "auto";

		contenedorCuerpo.appendChild(this.dobleContenedor);
		this.dobleContenedor.style.width = "100%";
		this.dobleContenedor.style.height = contenedorCuerpo.clientHeight + "px"; //TODO, atender esto en los resizes de tabla...
		this.dobleContenedor.style.overflow = "auto";

		const columnaCabecera = document.createElement("DIV");
		this.dobleContenedor.appendChild(columnaCabecera);
		columnaCabecera.classList.add("columna");
		//columnaCabecera.style.width = "25%";
		columnaCabecera.style.height = "100%";
		columnaCabecera.style.position = "sticky";
		columnaCabecera.style.zIndex = "1";
		columnaCabecera.style.left = 0;
		
		//columnaCabecera.style.overflowX = "scroll";
		const tablaCabecera = document.createElement("TABLE");
		columnaCabecera.appendChild(tablaCabecera);
		tablaCabecera.classList.add("w3-table-all");
		tablaCabecera.classList.add("columnaRegistro");
		for (let i = 0; i < this.nombreColumnasCabecera.length; i++) {
			const fila = document.createElement("TR");
			tablaCabecera.appendChild(fila);
			fila.style.maxHeight = altoFila;
			if (this.columnasObj[i].hidden) {
				fila.style.display = "none";
			}
			if (this.columnasObj[i].units != '-') {
				fila.innerHTML = `<th>${this.columnasObj[i].name} [${this.columnasObj[i].units}]</th>`;//`<th>${this.nombreColumnasCabecera[i]}</th>`;
			} else {
				fila.innerHTML = `<th>${this.columnasObj[i].name}</th>`;//`<th>${this.nombreColumnasCabecera[i]}</th>`;
			}

			//hover sobre celda y da informacion sobre valor nominal, tolerancia inferior y superior
			//si no se dispone del valor nominal, no se muestra
			if (this.columnasObj[i].nominalValue != undefined && this.columnasObj[i].units != "-") {
				fila.firstChild.classList.add("w3-hover-grey");
				fila.title = 
`${this.columnasObj[i].name}:
	${traductor.GetText('message-data-title-tol-min')}: ${this.columnasObj[i].toleranciaMin} ${this.columnasObj[i].units}
	${traductor.GetText('message-data-title-nominal')}: ${this.columnasObj[i].nominalValue} ${this.columnasObj[i].units}
	${traductor.GetText('message-data-title-tol-max')}: ${this.columnasObj[i].toleranciaMax} ${this.columnasObj[i].units}
`;
			} else if (this.columnasObj[i].toleranciaMin != undefined && this.columnasObj[i].units != "-"){
				fila.firstChild.classList.add("w3-hover-grey");
				fila.title = 
`${this.columnasObj[i].name}:
	${traductor.GetText('message-data-title-tol-min')}: ${this.columnasObj[i].toleranciaMin} ${this.columnasObj[i].units}
	${traductor.GetText('message-data-title-tol-max')}: ${this.columnasObj[i].toleranciaMax} ${this.columnasObj[i].units}
`;
			}
			
		}

		this.cuerpoTabla.classList.add("corredera");
		//this.cuerpoTabla.style.maxWidth = "75%";
		this.cuerpoTabla.style.height = "100%";
		//this.cuerpoTabla.style.borderLeft = "2px solid rgb(221, 221, 221)";
		this.dobleContenedor.appendChild(this.cuerpoTabla);	
	}

	dibujarTablaTraspuestaRolling() {
		const altoFila = (100/this.nombreColumnasCabecera.length) + "%";
		
		//escribimos cada fila según el orden de aparición
		for (let i = 0; i < this.columnasObj[0].nuevosY.length; i++) {
			const divColumna = document.createElement("DIV");

			if (this.lifo == false) {
				this.cuerpoTabla.appendChild(divColumna);
			} else {
				this.cuerpoTabla.prepend(divColumna);
			}


			divColumna.classList.add("columna");
			divColumna.style.height = "100%";

			const tablaRegistro = document.createElement("TABLE");
			divColumna.appendChild(tablaRegistro);
			tablaRegistro.classList.add("w3-table-all");
			tablaRegistro.style.height = "100%";

			if (this.interactive == true) { 
				tablaRegistro.classList.add("columnaInteractive");
				tablaRegistro.addEventListener("click", () => {
					const elementosTabla = this.elementoTabla.querySelectorAll("table");
					for (let k = 0; k < elementosTabla.length; k++) {
						elementosTabla[k].classList.remove("interactivoSeleccionado");
					}
					tablaRegistro.classList.add("interactivoSeleccionado");
					let valores = "";
					for (let k = 0; k < this.columnasObj.length; ++k) {
						valores += `${this.columnasObj[k].name}=${tablaRegistro.children[k].children[0].textContent}:`;  // "nombreColumna=valorCelda: ..."
					}
					const comando = [[this.command, valores]];
					SendRemoteInterfaceControl(comando);
				});
			}

			for (let j = 0; j < this.columnasObj.length; j++) {
				let valor = this.columnasObj[j].nuevosY[i];

				const filaResultado = document.createElement("TR");
				tablaRegistro.appendChild(filaResultado);
				if (valor == undefined) {
					filaResultado.innerHTML = `<td>---</td>`;
				} else {
					let colorCelda = null;
					if (this.columnasObj[-1] != undefined) {
						colorCelda = this.columnasObj[-1].nuevosY[i];  // Cojo el color de la columna secreta de colores de fila
					}
					if (colorCelda == null) {
						colorCelda = this.columnasObj[j].getColor(valor);
					}
					filaResultado.style.backgroundColor = ParseColor(colorCelda);
					const colorTexto = getTextColor(ParseColor(colorCelda));
					filaResultado.style.color = colorTexto;
					if (j > 0) {null}
					if (this.decimals != undefined) {
						valor = valor.toFixed(this.decimals);
					}
					filaResultado.innerHTML = `<td style="background-color:${colorCelda};">${valor}</td>`; 
				}
				filaResultado.style.height = altoFila;
				if (this.columnasObj[j].hidden) {
					filaResultado.style.display = "none";
				}
			}
		}
		const registrosSobrantes = this.cuerpoTabla.childElementCount - this.length;
		for (let i = 0; i < registrosSobrantes; i++) { //eliminamos los primeros registros, tantos como sobren
			if (this.lifo == false) {
				this.cuerpoTabla.removeChild(this.cuerpoTabla.childNodes[0]);
			} else {
				this.cuerpoTabla.removeChild(this.cuerpoTabla.childNodes[this.cuerpoTabla.childElementCount-1]);
			}
		}
	}
	dibujarTablaTraspuesta() {
		this.elementoTabla.style.height = "100%";
		if (this.rolling == true) {
			this.dibujarTablaTraspuestaRolling();
			return;
		}

		this.cuerpoTabla.innerHTML = ""; //vaciamos el cuerpo de la Tabla

		const altoFila = (100/this.nombreColumnasCabecera.length) + "%";

		//escribimos cada fila según el orden de aparición
		for (let i = 0; i < this.columnasObj[0].y.length; i++) {
			const divColumna = document.createElement("DIV");
			divColumna.classList.add("columna");

			if (this.lifo == false) {
				this.cuerpoTabla.appendChild(divColumna);
			} else {
				this.cuerpoTabla.prepend(divColumna);
			}
			
			//divColumna.classList.add("columna");

			const tablaRegistro = document.createElement("TABLE");
			divColumna.appendChild(tablaRegistro);
			tablaRegistro.classList.add("w3-table-all");
			//tablaRegistro.classList.add("columnaRegistro");
			tablaRegistro.style.height = "100%";

			if (this.interactive == true) { 
				tablaRegistro.classList.add("columnaInteractive");
				tablaRegistro.addEventListener("click", () => {
					const elementosTabla = this.elementoTabla.querySelectorAll("table");
					for (let k = 0; k < elementosTabla.length; k++) {
						elementosTabla[k].classList.remove("interactivoSeleccionado");
					}
					tablaRegistro.classList.add("interactivoSeleccionado");
					let valores = "";
					for (let k = 0; k < this.columnasObj.length; ++k) {
						valores += `${this.columnasObj[k].name}=${tablaRegistro.children[k].children[0].textContent}:`;  // "nombreColumna=valorCelda: ..."
					}
					const comando = [[this.command, valores]];
					SendRemoteInterfaceControl(comando);
				});
			}

			for (let j = 0; j < this.columnasObj.length; j++) {
				let valor = this.columnasObj[j].y[i];

				const filaResultado = document.createElement("TR");
				tablaRegistro.appendChild(filaResultado);
				if (valor == undefined) {
					filaResultado.innerHTML = `<td>---</td>`;
				} else {
					let colorCelda = null;
					if (this.columnasObj[-1] != undefined) {
						colorCelda = this.columnasObj[-1].y[i];  // Cojo el color de la columna secreta de colores de fila
					}
					if (colorCelda == null) {
						colorCelda = this.columnasObj[j].getColor(valor);
					}
					filaResultado.style.backgroundColor = ParseColor(colorCelda);
					const colorTexto = getTextColor(ParseColor(colorCelda));
					filaResultado.style.color = colorTexto;
					//if (j > 0) {filaResultado.style.borderLeft = "1px solid #eee";}
					if (this.decimals != undefined) {
						valor = valor.toFixed(this.decimals);
					}
					filaResultado.innerHTML = `<td style="background-color:${colorCelda};">${valor}</td>`;
				}
				filaResultado.style.height = altoFila;
				if (this.columnasObj[j].hidden) {
					filaResultado.style.display = "none";
				}
			}
		}
	}
	
	dibujarTablaRolling() {
		//escribimos cada fila
		const tablaResultados = this.cuerpoNoTraspuesta;

		//primero le quitamos la fila de cabecera de incognito
		if (tablaResultados.childNodes.length > 0) {
			tablaResultados.removeChild(tablaResultados.childNodes[0]);
		}

		//escribimos cada fila según el orden de aparición
		for (let i = 0; i < this.columnasObj[0].nuevosY.length; i++) {
			const filaResultados = document.createElement("TR");

			if (this.interactive == true) { 
				filaResultados.classList.add("filaInteractive");
				filaResultados.addEventListener("click", () => {
					const elementosTabla = this.elementoTabla.querySelectorAll("tr");
					for (let k = 0; k < elementosTabla.length; k++) {
						elementosTabla[k].classList.remove("interactivoSeleccionado");
					}
					filaResultados.classList.add("interactivoSeleccionado");
					let valores = "";
					for (let k = 0; k < this.columnasObj.length; ++k) {
						valores += `${this.columnasObj[k].name}=${filaResultados.children[k].textContent}:`;  // "nombreColumna=valorCelda: ..."
					}
					const comando = [[this.command, valores]];
					SendRemoteInterfaceControl(comando);
				});
			}

			for (let j = 0; j < this.columnasObj.length; j++) {
				let valor = this.columnasObj[j].nuevosY[i];
				const celdaResultado = document.createElement("TD");
				if (valor == undefined) {
					valor = "---";
				} else {
					let colorCelda = null;
					if (this.columnasObj[-1] != undefined) {
						colorCelda = this.columnasObj[-1].nuevosY[i];  // Cojo el color de la columna secreta de colores de fila
					}					
					if (colorCelda == null) {
						colorCelda = this.columnasObj[j].getColor(valor);
					}
					celdaResultado.style.backgroundColor = ParseColor(colorCelda);
					const colorTexto = getTextColor(ParseColor(colorCelda));
					celdaResultado.style.color = colorTexto;
					if (j > 0) {celdaResultado.style.borderLeft = "1px solid #eee";}
				}
				if (this.decimals != undefined) {
					valor = valor.toFixed(this.decimals);
				}
				celdaResultado.innerHTML = valor;
				if (this.columnasObj[j].hidden) {
					celdaResultado.style.display = "none";
				}
				filaResultados.appendChild(celdaResultado);
			}

			if (this.lifo == false) {
				tablaResultados.appendChild(filaResultados);
			} else {
				tablaResultados.prepend(filaResultados);
			}			
		}

		const registrosSobrantes = tablaResultados.childElementCount - this.length;
		for (let i = 0; i < registrosSobrantes; i++) { //eliminamos los primeros registros, tantos como sobren
			if (this.lifo == false) {
				tablaResultados.removeChild(tablaResultados.childNodes[0]);
			} else {
				tablaResultados.removeChild(tablaResultados.childNodes[tablaResultados.childElementCount-1]);
			}
		}

		//metemos la fila de cabecera de incognito al principio, para sacar los anchos de las columnas
		tablaResultados.prepend(this.filaCabecera); //es invisible

		//copiar y pegar los anchos de this.filaCabecera a tabla cabecera
		const filaCabeceraEstatica = this.tablaCabecera.childNodes[0].childNodes[0];
		for (let i = 0; i < filaCabeceraEstatica.childElementCount; i++) {
			filaCabeceraEstatica.childNodes[i].style.minWidth = this.filaCabecera.childNodes[i].clientWidth + "px";
		}
 
	}
	dibujarTabla() {
		this.botonCSV.removeAttribute("disabled");//liberamos el boton de guardar tablas en csv

		if (this.transpose == true) {
			this.dibujarTablaTraspuesta();
			return;
		} else if (this.rolling == true) {
			this.dibujarTablaRolling();
			return;
		}

		this.cuerpoNoTraspuesta.innerHTML = ""; //vaciamos la tablaNoTraspuesta
		const tablaResultados = this.cuerpoNoTraspuesta;

		//escribimos cada fila según el orden de aparición
		for (let i = 0; i < this.columnasObj[0].y.length; i++) {
			const filaResultados = document.createElement("TR");

			if (this.interactive == true) { 
				filaResultados.classList.add("filaInteractive");
				filaResultados.addEventListener("click", () => {
					const elementosTabla = this.elementoTabla.querySelectorAll("tr");
					for (let k = 0; k < elementosTabla.length; k++) {
						elementosTabla[k].classList.remove("interactivoSeleccionado");
					}
					filaResultados.classList.add("interactivoSeleccionado");
					let valores = "";
					for (let k = 0; k < this.columnasObj.length; ++k) {
						valores += `${this.columnasObj[k].name}=${filaResultados.children[k].textContent}:`;  // "nombreColumna=valorCelda: ..."
					}
					const comando = [[this.command, valores]];
					SendRemoteInterfaceControl(comando);
				});
			}

			for (let j = 0; j < this.columnasObj.length; j++) {
				let valor = this.columnasObj[j].y[i];	
				const celdaResultado = document.createElement("TD");
				if (valor == undefined) {
					valor = "---";
				} else {
					let colorCelda = null;
					if (this.columnasObj[-1] != undefined) {
						colorCelda = this.columnasObj[-1].y[i];  // Cojo el color de la columna secreta de colores de fila
					}					
					if (colorCelda == null) {
						colorCelda = this.columnasObj[j].getColor(valor);
					}
					celdaResultado.style.backgroundColor = ParseColor(colorCelda);
					const colorTexto = getTextColor(ParseColor(colorCelda));
					celdaResultado.style.color = colorTexto;
					if (j > 0) {celdaResultado.style.borderLeft = "1px solid #eee";}
				}
				if (this.decimals != undefined) {
					valor = valor.toFixed(this.decimals);
				}
				celdaResultado.innerHTML = valor;
				if (this.columnasObj[j].hidden) {
					celdaResultado.style.display = "none";
				}
				filaResultados.appendChild(celdaResultado);
			}
			if (this.lifo == false) {
				tablaResultados.appendChild(filaResultados);
			} else {
				tablaResultados.prepend(filaResultados);
			}	
		}

		//metemos la fila de cabecera de incognito al principio, para sacar los anchos de las columnas
		tablaResultados.prepend(this.filaCabecera); //es invisible

		//copiar y pegar los anchos de this.filaCabecera a tabla cabecera
		const filaCabeceraEstatica = this.tablaCabecera.childNodes[0].childNodes[0];
		for (let i = 0; i < filaCabeceraEstatica.childElementCount; i++) {
			filaCabeceraEstatica.childNodes[i].style.minWidth = this.filaCabecera.childNodes[i].clientWidth + "px";
		}
	}

	asociarColumna(objetoColumna) {
		if (objetoColumna.id == "rowcolor") {
			objetoColumna.setOrden = -1;
			this.columnasObj[-1] = objetoColumna;  // La columna con colores se va a un índice secreto
		} else {
			objetoColumna.setOrden = this.columnasObj.length;
			this.columnasObj.push(objetoColumna);	
		}
	}

	set setCabecera(nombreColumnasCabecera) {
		this.nombreColumnasCabecera = nombreColumnasCabecera;
	}

	reajustarTabla(htmlDefined) {
		if (htmlDefined == true) {
			this.dobleContenedor.style.height = "100%";
			//copiar y pegar los anchos de this.filaCabecera a tabla cabecera, si tenemos medidas
			if (this.tablaCabecera.childNodes[0] != undefined) {
				const filaCabeceraEstatica = this.tablaCabecera.childNodes[0].childNodes[0];
				for (let j = 0; j < filaCabeceraEstatica.childElementCount; j++) {
					filaCabeceraEstatica.childNodes[j].style.minWidth = this.filaCabecera.childNodes[j].clientWidth + "px";
				}
			}
		} else {
			//la tabla traspuesta necesita modificar "manualmente" la altura del contenedor
			if (this.transpose == true) {
				this.dobleContenedor.style.display = "none";
				const alturaPadre = this.dobleContenedor.parentElement.clientHeight;
				this.dobleContenedor.style.height = alturaPadre + "px";
				this.dobleContenedor.style.display = "block";
			}
			//copiar y pegar los anchos de this.filaCabecera a tabla cabecera, si tenemos medidas
			if (this.tablaCabecera.childNodes[0] != undefined) {
				const filaCabeceraEstatica = this.tablaCabecera.childNodes[0].childNodes[0];
				for (let j = 0; j < filaCabeceraEstatica.childElementCount; j++) {
					filaCabeceraEstatica.childNodes[j].style.minWidth = this.filaCabecera.childNodes[j].clientWidth + "px";
				}
			}
		}

	}
	reajustarTablaXY() {
		this.dobleContenedor.style.height = "100%";
		//copiar y pegar los anchos de this.filaCabecera a tabla cabecera, si tenemos medidas
		if (this.tablaCabecera.childNodes[0] != undefined) {
			const filaCabeceraEstatica = this.tablaCabecera.childNodes[0].childNodes[0];
			for (let j = 0; j < filaCabeceraEstatica.childElementCount; j++) {
				filaCabeceraEstatica.childNodes[j].style.minWidth = this.filaCabecera.childNodes[j].clientWidth + "px";
			}
		}
	}

	updateName(newName) {
		this.name = newName;
		this.contenedorTitulo.innerHTML = `<h5>${this.name}</h5>`;
		this.contenedorTitulo.appendChild(this.botonCSV);
	}

	clearContainer() {
		if (this.transpose) {
			this.cuerpoTabla.innerHTML = ""; //vaciamos el cuerpo de la Tabla, si es traspuesta
		} else {
			this.cuerpoNoTraspuesta.innerHTML = ""; //vaciamos la tablaNoTraspuesta
		}

		this.datetimeColumna.y = [];
		for (let i = -1; i < this.columnasObj.length; i++) {
			this.columnasObj[i].y = [];
		}
	}

	// Selecciona la fila donde se encuentre tal valor en la columna independiente
	seleccionarFila(valorASeleccionar) {
		if (this.transpose == false && this.rolling == true) {
			const numeroFilas = this.columnasObj[0].nuevosY.length;
			for (let i = 0; i <= numeroFilas; i++) {
				const filaResultados = this.cuerpoNoTraspuesta.childNodes[i];
				const valor = filaResultados.childNodes[0].innerHTML;
				if (valor == valorASeleccionar) {
					const elementosTabla = this.elementoTabla.querySelectorAll("tr");
					for (let j = 0; j < elementosTabla.length; j++) {
						elementosTabla[j].classList.remove("interactivoSeleccionado");
					}
					filaResultados.classList.add("interactivoSeleccionado");
					return;
				}
			}	
		} else if (this.transpose == false && this.rolling == false) {
			const numeroFilas = this.columnasObj[0].y.length;
			for (let i = 0; i <= numeroFilas; i++) {
				const filaResultados = this.cuerpoNoTraspuesta.childNodes[i];
				const valor = filaResultados.childNodes[0].innerHTML;
				if (valor == valorASeleccionar) { 
					const elementosTabla = this.elementoTabla.querySelectorAll("tr");
					for (let j = 0; j < elementosTabla.length; j++) {
						elementosTabla[j].classList.remove("interactivoSeleccionado");
					}
					filaResultados.classList.add("interactivoSeleccionado");
					return;
				}
			}
		} else if (this.transpose == true && this.rolling == true) {
			const numeroFilas = this.columnasObj[0].nuevosY.length;
			for (let i = 0; i <= numeroFilas; i++) {
				const tablaRegistro = this.cuerpoTabla.childNodes[i].children[0];
				const valor = tablaRegistro.childNodes[0].children[0].innerHTML;
				if (valor == valorASeleccionar) { 
					const elementosTabla = this.elementoTabla.querySelectorAll("table");
					for (let k = 0; k < elementosTabla.length; k++) {
						elementosTabla[k].classList.remove("interactivoSeleccionado");
					}
					tablaRegistro.classList.add("interactivoSeleccionado");
					return;
				}
			}
		} else if (this.transpose == true && this.rolling == false) {
			const numeroFilas = this.columnasObj[0].y.length;
			for (let i = 0; i <= numeroFilas; i++) {
				const tablaRegistro = this.cuerpoTabla.childNodes[i].children[0];
				const valor = tablaRegistro.childNodes[0].children[0].innerHTML;
				if (valor == valorASeleccionar) { 
					const elementosTabla = this.elementoTabla.querySelectorAll("table");
					for (let k = 0; k < elementosTabla.length; k++) {
						elementosTabla[k].classList.remove("interactivoSeleccionado");
					}
					tablaRegistro.classList.add("interactivoSeleccionado");
					return;
				}
			}
		}
	}

}

function enlazarTablas(xmlDoc)
{
	const tablasXML = xmlDoc.getElementsByTagName("Table");
	for (let i = 0; i < tablasXML.length; i++) {
		const idTabla = tablasXML[i].getAttribute("id");
		const nameTabla = tablasXML[i].getAttribute("name");
		const rollingTabla = tablasXML[i].getAttribute("rolling").toLowerCase() == 'true';
		const lengthTabla = parseInt(tablasXML[i].getAttribute("length"));
		const transposeTabla = tablasXML[i].getAttribute("transpose").toLowerCase() == 'true';
		const lifoTabla = tablasXML[i].getAttribute("lifo").toLowerCase() == 'true';

		const objetoTabla = new Tabla(nameTabla, rollingTabla, lengthTabla, transposeTabla, lifoTabla);
		objetoTabla.id = idTabla;
		
		const columnIndex = tablasXML[i].getElementsByTagName("ColumnIndex")[0];
		const nameColInd = columnIndex.getAttribute("name");
		const idColInd = columnIndex.getAttribute("xId");
		let hiddenColInd = false;
		if (columnIndex.getAttribute("hidden")) {
			hiddenColInd = columnIndex.getAttribute("hidden").toLowerCase() == "true";
		}
		const objetoColumnaInd = new Columna(nameColInd, idColInd, lengthTabla);
		objetoColumnaInd.hidden = hiddenColInd;
		//cazar señal independiente
		for (let k = 0; k < objetosSeñal.length; k++) {
			if (idColInd == objetosSeñal[k].id) {
				objetoColumnaInd.units = objetosSeñal[k].units;
				break;
			}
		}
		objetoTabla.asociarColumna(objetoColumnaInd);

		const columnsData = tablasXML[i].getElementsByTagName("ColumnData");
		const nombreColumnasCabecera = [];
		nombreColumnasCabecera.push(nameColInd);
		for (let j = 0; j < columnsData.length; j++) {
			const nameColData = columnsData[j].getAttribute("name");
			const idColData = columnsData[j].getAttribute("yId");
			const colorInrangeColData = ParseColor(columnsData[j].getAttribute("colorInrange"));
			const colorOutrangeColData = ParseColor(columnsData[j].getAttribute("colorOutrange"));
			let individualCellColor = false;
			if (columnsData[j].getAttribute("individualCellColor")) {
				individualCellColor = columnsData[j].getAttribute("individualCellColor").toLowerCase() == "true";
			}
			let hiddenColData = false;
			if (columnsData[j].getAttribute("hidden")) {
				hiddenColData = columnsData[j].getAttribute("hidden").toLowerCase() == "true";
			}
			const objetoColumna = new Columna(nameColData, idColData, lengthTabla, colorInrangeColData, colorOutrangeColData, individualCellColor);
			objetoColumna.hidden = hiddenColData;
			//cazar señal dependiente
			for (let k = 0; k < objetosSeñal.length; k++) {
				if (idColData == objetosSeñal[k].id) {
					objetoColumna.nominalValue = objetosSeñal[k].nominal;
					objetoColumna.toleranciaMin = objetosSeñal[k].range[0];
					objetoColumna.toleranciaMax = objetosSeñal[k].range[1];
					objetoColumna.units = objetosSeñal[k].units;
					break;
				}
			}
			objetoTabla.asociarColumna(objetoColumna);
			nombreColumnasCabecera.push(nameColData);
		}
		const objetoColumnaColores = new Columna("Columna Secreta Colores", "rowcolor", lengthTabla);
		objetoTabla.asociarColumna(objetoColumnaColores);
		objetoTabla.setCabecera = nombreColumnasCabecera;
		objetosTabla.push(objetoTabla);
	
		objetoTabla.enlazarConDiv();

		// Nos ocupamos de si es InteractiveTabla
		objetoTabla.interactive = false;
		for (let i = 0; i < objetosInteractiveTable.length; i++) {
			if (objetoTabla.id == objetosInteractiveTable[i].id) {
				objetoTabla.command = objetosInteractiveTable[i].command;
				objetoTabla.interactive = true;
				break;
			}
		}
	}
}

function enlazarTablasXY(xmlDoc)
{
	const tablasXML = xmlDoc.getElementsByTagName("TableXY");
	for (let i = 0; i < tablasXML.length; i++) {
		const idTabla = tablasXML[i].getAttribute("id");
		const nameTabla = tablasXML[i].getAttribute("name");
		const rollingTabla = tablasXML[i].getAttribute("rolling").toLowerCase() == 'true';
		const lengthTabla = parseInt(tablasXML[i].getAttribute("length"));
		const transposeTabla = tablasXML[i].getAttribute("transpose").toLowerCase() == 'true';
		const lifoTabla = tablasXML[i].getAttribute("lifo").toLowerCase() == 'true';
		const signalIdTabla = tablasXML[i].getAttribute("signalId");
		const polarTabla = tablasXML[i].getAttribute("polar").toLowerCase() == 'true';
		const decimalesTabla = tablasXML[i].getAttribute("decimals");
		const colorInrangeTabla = ParseColor(tablasXML[i].getAttribute("colorInrange"));
		const colorOutrangeTabla = ParseColor(tablasXML[i].getAttribute("colorOutrange"));
		let individualCellColor = false;
		if (tablasXML[i].getAttribute("individualCellColor")) {
			individualCellColor = tablasXML[i].getAttribute("individualCellColor").toLowerCase() == "true";
		}

		const objetoTablaXY = new Tabla(nameTabla, rollingTabla, lengthTabla, transposeTabla, lifoTabla);
		objetoTablaXY.id = idTabla;
		objetoTablaXY.idSignal = signalIdTabla;//le añadimos la id de señal XY como nueva propiedad
		objetoTablaXY.polar = polarTabla;
		objetoTablaXY.decimals = decimalesTabla;

		const nombreColumnasCabecera = [];
		//Tabla especial XY, tenemos 4 columnas: X, Y, R y Theta
		const columnaX = new Columna("X", null, lengthTabla, colorInrangeTabla, colorOutrangeTabla, individualCellColor);
		objetoTablaXY.asociarColumna(columnaX);
		nombreColumnasCabecera.push("X");
		const columnaY = new Columna("Y", null, lengthTabla, colorInrangeTabla, colorOutrangeTabla, individualCellColor);
		objetoTablaXY.asociarColumna(columnaY);
		nombreColumnasCabecera.push("Y");
		const columnaR = new Columna("R", null, lengthTabla, colorInrangeTabla, colorOutrangeTabla, individualCellColor);
		objetoTablaXY.asociarColumna(columnaR);
		nombreColumnasCabecera.push("R");
		const columnaTheta = new Columna("θ", null, lengthTabla, colorInrangeTabla, colorOutrangeTabla, individualCellColor);
		objetoTablaXY.asociarColumna(columnaTheta);
		nombreColumnasCabecera.push("θ");

		objetoTablaXY.setCabecera = nombreColumnasCabecera;

		//cazar señalXY que corresponde a la linea
		//quitar nombre de ejes, unidades, etc
		for (let k = 0; k < objetosSeñal.length; k++) {
			if (objetosSeñal[k].id == signalIdTabla) {

				columnaX.toleranciaMin = objetosSeñal[k].range[0];
				columnaX.toleranciaMax = objetosSeñal[k].range[1];
				columnaY.toleranciaMin = objetosSeñal[k].range[2];
				columnaY.toleranciaMax = objetosSeñal[k].range[3];
				if  (objetosSeñal[k].range.length > 4) {
					columnaR.toleranciaMin = objetosSeñal[k].range[4];
					columnaR.toleranciaMax = objetosSeñal[k].range[5];
				}
				//columnaTheta.toleranciaMin = 0;
				//columnaTheta.toleranciaMax = 2 * Math.PI;
				columnaX.units = objetosSeñal[k].units[0];
				columnaY.units = objetosSeñal[k].units[1];
				columnaR.units = objetosSeñal[k].units[0]; //estamos asumiendo que x e y tienen las mismas unidades
				columnaTheta.units = "rad";
			}
		}

		objetosTablaXY.push(objetoTablaXY);
		objetoTablaXY.enlazarConDiv();
			
	}


}
