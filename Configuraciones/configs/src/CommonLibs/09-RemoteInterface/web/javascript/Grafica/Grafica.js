class Grafica {
	constructor(name, rolling, length) {
		this.name = name;//en principio construimos con los valores obligatorios
		this.objetosLinea = [];//arreglo de objetos linea
		this.data = [];//arreglo que contiene las lineas listas para graficar

		this.rolling = rolling; //true o false
		this.length = length;
		this.botonCSV = document.createElement("BUTTON");

		this.layout = {};

		this.xAxisName = "";
		this.yAxis1Name = "";
		this.yAxis2Name = "";
		this.yAxis3Name = "";
		this.yAxis4Name = "";

		this.yAxis1ScaleRange = null;
		this.yAxis2ScaleRange = null;
		this.yAxis3ScaleRange = null;
		this.yAxis4ScaleRange = null;
		this.elementoGrafica = document.getElementById(this.name);
	}

	defineLayout(numEjes) {
		const fuente = "Roboto"; //hay que especificar manualmente la fuente...
		//primero quitamos los 3 ultimos caracteres sobrantes " / " a los nombres de los ejes 
		this.yAxis1Name = this.yAxis1Name.slice(0, this.yAxis1Name.length-3);
		this.yAxis2Name = this.yAxis2Name.slice(0, this.yAxis2Name.length-3);
		this.yAxis3Name = this.yAxis3Name.slice(0, this.yAxis3Name.length-3);
		this.yAxis4Name = this.yAxis4Name.slice(0, this.yAxis4Name.length-3);
		if (numEjes == 1) {
			this.layout = {
				xaxis: {tickfont:{family:fuente},title:{text:this.xAxisName, font:{family:fuente}}, domain: [0, 1] }, //indica el dominio de X, indica el rango de dibujo dentro del contenedor, no de los puntos
				yaxis: {tickfont:{family:fuente},title:{text:this.yAxis1Name, font:{family:fuente}}, range: this.yAxis1ScaleRange },
				title: {text:`<b>${this.name}</b>`, font:{family:fuente}},
				showgrid: true,
				showlegend: true,
				margin: { //si no tenemos titulos en los ejes... si tuvieramos se deja por defecto...
					l: 80,
					r: 40, 
					t: 80,
					b: 80,
					pad: 12 //12
				},
				
				legend: {
					//x: 0.0,
					//y: 1.15, //this.legendTop
					//orientation: "h",
					font:{family:fuente}
				}
				
			};
		} else if (numEjes == 2) {
			this.layout = {

				xaxis: {tickfont:{family:fuente},title:{text:this.xAxisName, font:{family:fuente}}, domain: [0, 1]}, //indica el dominio de X, indica el rango de dibujo dentro del contenedor, no de los puntos
				yaxis: {tickfont:{family:fuente},title:{text:this.yAxis1Name, font:{family:fuente}}, range: this.yAxis1ScaleRange },
				yaxis2: {tickfont:{family:fuente},title:{text:this.yAxis2Name, font:{family:fuente}}, range: this.yAxis2ScaleRange, side: 'right', anchor: 'x', overlaying: 'y'},

				title: {text:`<b>${this.name}</b>`, font:{family:fuente}},
				showgrid: true,
				showlegend: true,
				margin: { //si no tenemos titulos en los ejes... si tuvieramos se deja por defecto...
					l: 80,
					r: 80, 
					t: 80,
					b: 80,
					pad: 12 //12
				},
				legend: {
					x: 0.0,
					y: 1.15, //this.legendTop
					orientation: "h",
					font:{family:fuente}
				}
			};
		} else if (numEjes == 3) {
			this.layout = {

				xaxis: {tickfont:{family:fuente},title:{text:this.xAxisName, font:{family:fuente}}, domain: [0.1, 1]}, //indica el dominio de X, indica el rango de dibujo dentro del contenedor, no de los puntos
				yaxis: {tickfont:{family:fuente},title:{text:this.yAxis1Name, font:{family:fuente}}, range: this.yAxis1ScaleRange },
				yaxis2: {tickfont:{family:fuente},title:{text:this.yAxis2Name, font:{family:fuente}}, range: this.yAxis2ScaleRange, side: 'right', anchor: 'x', overlaying: 'y'},
				yaxis3: {tickfont:{family:fuente},title:{text:this.yAxis3Name, font:{family:fuente}}, range: this.yAxis3ScaleRange, side: 'left', anchor: 'free', overlaying: 'y', position:0.0},

				title: {text: `<b>${this.name}</b>`, font:{family:fuente}},
				showgrid: true,
				showlegend: true,
				margin: {
					l: 80,
					r: 80, 
					t: 80,
					b: 80,
					pad: 12 //12
				},
				legend: {
					x: 0.10,
					y: 1.15, //this.legendTop
					orientation: "h",
					font:{family:fuente}
				}
			};
		} else if (numEjes == 4) {
			this.layout = {
				xaxis: {tickfont:{family:fuente},title:{text:this.xAxisName, font:{family:fuente}}, domain: [0.1, 0.9]}, //indica el dominio de X, indica el rango de dibujo dentro del contenedor, no de los puntos
				yaxis: {tickfont:{family:fuente},title:{text:this.yAxis1Name, font:{family:fuente}}, range: this.yAxis1ScaleRange },
				yaxis2: {tickfont:{family:fuente},title:{text:this.yAxis2Name, font:{family:fuente}}, range: this.yAxis2ScaleRange, side: 'right', anchor: 'x', overlaying: 'y'},
				yaxis3: {tickfont:{family:fuente},title:{text:this.yAxis3Name, font:{family:fuente}}, range: this.yAxis3ScaleRange, side: 'left', anchor: 'free', overlaying: 'y', position:0.0},
				yaxis4: {tickfont:{family:fuente},title:{text:this.yAxis4Name, font:{family:fuente}}, range: this.yAxis4ScaleRange, side: 'right', anchor: 'free', overlaying: 'y', position:1.0},

				title: {text:`<b>${this.name}</b>`, font:{family:fuente}},
				showgrid: true,
				showlegend: true,
				margin: {
					l: 80,
					r: 80, 
					t: 80,
					b: 80,
					pad: 12 //12
				},
				legend: {
					x: 0.10,
					y: 1.15, //this.legendTop
					orientation: "h",
					font:{family:fuente}
				}
			};
		}
	}

	enlazarConDiv() {
		//preparamos un contenedor dentro del contenedor existente, así controlamos bien la posicion absolute del boton CSV
		this.containerGraph = document.createElement("DIV");
		this.elementoGrafica.appendChild(this.containerGraph);
		this.containerGraph.id = this.name + "Container";
		this.containerGraph.style.position = "relative";
		this.containerGraph.style.width = "100%";
		this.containerGraph.style.height = "100%";

		this.data = [];
		for (let i = 0; i < this.objetosLinea.length; i++) {
			this.data.push(this.objetosLinea[i].getLinea);
		}
		Plotly.newPlot(this.name + "Container", this.data, this.layout, {responsive: true, displaylogo: false});
		//extirpamos el punto original pero las trazas siguen ahi para adjuntar nuevos puntos
		for (let i = 0; i < this.data.length; i++) {
			if (this.rolling == true) {
				//le quitamos al data de cada linea sus punteros a this.x, this.y...
				this.data[i].x = [0];
				this.data[i].y = [0];
			}
			this.data[i].x.shift();
			this.data[i].y.shift();
		}

		//boton para descargar csv
		//dibujar un boton que nos permita descargar la grafica en formato CSV
		//tengo que hacer un container para el boton...
		const containerButtonCSV = document.createElement("DIV");
		//document.getElementById(this.name).appendChild(containerButtonCSV);
		containerButtonCSV.style.position = "relative";
		//document.getElementById(this.name).appendChild(this.botonCSV);
		this.containerGraph.appendChild(this.botonCSV);
		this.botonCSV.classList.add("w3-button");
		this.botonCSV.title = traductor.GetText('message-save-graph');
		this.botonCSV.style.position = "absolute";
		this.botonCSV.style.top = "4px";
		this.botonCSV.style.left = "4px";
		this.botonCSV.innerHTML = `&#128190;`;//en blanco y negro: &#128427; `<i class="fa fa-save"></i>`;
		this.botonCSV.disabled = "true";
		const objetoGrafica = this;
		this.botonCSV.onclick = function () { //descargamos el CSV de lo que haya... En principio solo guarda bien si x es igual para todas las señales dentro de la grafica
			const csvArreglo = [];
			const filaTitulos = [];
			filaTitulos.push("Datetime Received");
			filaTitulos.push(objetoGrafica.xAxisName);
			let maxLength = 0;
			for (let i = 0; i < objetoGrafica.objetosLinea.length; i++) {
				filaTitulos.push(`${objetoGrafica.objetosLinea[i].name} [${objetoGrafica.objetosLinea[i].units}]`);
				if (objetoGrafica.objetosLinea[i].x.length > maxLength) {
					maxLength = objetoGrafica.objetosLinea[i].x.length;
				}
			}
			csvArreglo.push(filaTitulos);

			for (let i = 0; i < maxLength; i++) {
				const nuevaFila = [];
				for (let j = 0; j < objetoGrafica.objetosLinea.length; j++) {
					if (j == 0) { //solo metemos una vez la variable independiente.
						nuevaFila.push(objetoGrafica.objetosLinea[j].datetimes[i]);
						nuevaFila.push(objetoGrafica.objetosLinea[j].x[i]);
					}
					nuevaFila.push(objetoGrafica.objetosLinea[j].y[i]);
				}
				csvArreglo.push(nuevaFila);
			}


			const csvContent = "data:text/csv;charset=utf-8," + csvArreglo.map(e => e.join("\t")).join("\n");
			csvArreglo.shift();
			const encodedUri = encodeURI(csvContent);
			const link = document.createElement("a"); //crea un elemento para poder descargar con el nombre...
			link.setAttribute("href", encodedUri);
			link.setAttribute("download", `${objetoGrafica.name}.csv`);
			document.body.appendChild(link);
			link.click(); 
			link.parentNode.removeChild(link);
		};
	}

	asociarLinea(objetoLinea) {
		objetoLinea.setOrden = this.objetosLinea.length;
		this.objetosLinea.push(objetoLinea);
	}

	dibujarLineas() {
		this.botonCSV.removeAttribute("disabled");//liberamos el boton de guardar logs en csv
		if (this.rolling == false) {
			this.data = [];
			for (let i = 0; i < this.objetosLinea.length; i++) {
				this.data.push(this.objetosLinea[i].getLinea);
			}
			//miguel, voy a probar con otra llamada en argumentos de react
			//Plotly.react(this.name, this.data, this.layout, {responsive: true, displaylogo: false});
			Plotly.react(this.name+"Container", this.data, this.layout, {responsive: true, displaylogo: false});
		} else { //this.rolling == true
			let xTrace = [];
			let yTrace = [];
			let ordenTrace = [];
			//recorremos las lineas de la grafica y cogemos los puntos nuevos para adjuntar luego a la grafica
			for (let i = 0; i < this.objetosLinea.length; i++) { 
				const linea = this.objetosLinea[i];

				const puntosDeMas = this.data[linea.ordenEnGrafica].x.length + linea.nuevosX.length - this.length;

				if (puntosDeMas > 0) {
					for (let i = 0; i < puntosDeMas; i++) {
						if (this.data[linea.ordenEnGrafica].x.length > 0) {
							this.data[linea.ordenEnGrafica].x.shift();
							this.data[linea.ordenEnGrafica].y.shift();
						} else {
							linea.nuevosX.shift();
							linea.nuevosY.shift();
						}
					}
				}
				xTrace.push(linea.nuevosX);
				yTrace.push(linea.nuevosY);
				ordenTrace.push(linea.ordenEnGrafica);
			}
			//extendemos la linea con lo aportado por la señal
			Plotly.extendTraces(this.name+"Container", { 
				x: xTrace, 
				y: yTrace 
			}, ordenTrace);
		}
	}

	updateName(newName) {
		this.name = newName;
		this.layout.title.text =`<b>${this.name}</b>`;
		this.containerGraph.id = this.name + "Container";
		Plotly.newPlot(this.name + "Container", this.data, this.layout, {responsive: true, displaylogo: false});
	}

	clearContainer() {
		this.elementoGrafica.innerHTML = "";
		this.enlazarConDiv();
	}
}

function enlazarGraficas(xmlDoc)
{
	//queda añadirle mas caracteristicas a la grafica... (titulo de ejes, escala de cada eje)
	const graficasXML = xmlDoc.getElementsByTagName("Graph");
	for (let i = 0; i < graficasXML.length; i++) {
		const idGraph = graficasXML[i].getAttribute("id");
		const nameGraph = graficasXML[i].getAttribute("name");
		const rollingGraph = graficasXML[i].getAttribute("rolling").toLowerCase() == 'true';
		const lengthGraph = parseInt(graficasXML[i].getAttribute("length"));
		const objetoGrafica = new Grafica(nameGraph, rollingGraph, lengthGraph);
		objetoGrafica.id = idGraph;

		//navega los distintos ejes de Graph: <YAxis1><YAxis2><YAxis3><YAxis4> no más
		const yAxis1 = graficasXML[i].getElementsByTagName("YAxis1")[0];
		const yAxis2 = graficasXML[i].getElementsByTagName("YAxis2")[0];
		const yAxis3 = graficasXML[i].getElementsByTagName("YAxis3")[0];
		const yAxis4 = graficasXML[i].getElementsByTagName("YAxis4")[0];

		const lineasyAxis1 = yAxis1 != null ? yAxis1.getElementsByTagName("Line") : [];
		for(let j = 0; j < lineasyAxis1.length; j++) {
			incorporarLinea(lineasyAxis1[j], objetoGrafica, "y1");
		}
		const lineasyAxis2 = yAxis2 != null ? yAxis2.getElementsByTagName("Line") : [];
		for(let j = 0; j < lineasyAxis2.length; j++) {
			incorporarLinea(lineasyAxis2[j], objetoGrafica, "y2");
		}
		const lineasyAxis3 = yAxis3 != null ? yAxis3.getElementsByTagName("Line") : [];
		for(let j = 0; j < lineasyAxis3.length; j++) {
			incorporarLinea(lineasyAxis3[j], objetoGrafica, "y3");
		}
		const lineasyAxis4 = yAxis4 != null ? yAxis4.getElementsByTagName("Line") : [];
		for(let j = 0; j < lineasyAxis4.length; j++) {
			incorporarLinea(lineasyAxis4[j], objetoGrafica, "y4");
		}

		const numeroEjes = 1*(yAxis1!=null) + 1*(yAxis2!=null) + 1*(yAxis3!=null) + 1*(yAxis4!=null);
		objetoGrafica.defineLayout(numeroEjes);
		objetosGrafica.push(objetoGrafica);
		objetoGrafica.enlazarConDiv();
	}
}

function incorporarLinea(linea, objetoGrafica, eje) {
	const nameLine = linea.getAttribute("name");
	const xIdLine = linea.getAttribute("xId");
	const yIdLine = linea.getAttribute("yId");
	const colorLine = ParseColor(linea.getAttribute("color"));
	const typeLine = linea.getAttribute("type").toLowerCase(); //"line" o "bar"
	const objetoLinea = new Linea(nameLine, xIdLine, yIdLine, colorLine, objetoGrafica.length, typeLine);
	objetoLinea.yaxis = eje;

	//cazar señal
	for (let i = 0; i < objetosSeñal.length; i++) {
		if (xIdLine == objetosSeñal[i].id && objetosSeñal[i].type == 0) {
			objetoGrafica.xAxisName = `${objetosSeñal[i].name} [${objetosSeñal[i].units}]`;
		}

		if (yIdLine == objetosSeñal[i].id && objetosSeñal[i].type == 1) {
			objetoLinea.units = objetosSeñal[i].units;
			const nuevoNombre = `${objetosSeñal[i].name} [${objetosSeñal[i].units}] / `;
			const scaleRange = objetosSeñal[i].scaleRange;
			switch (eje) {
				case ('y1'):
					objetoGrafica.yAxis1ScaleRange = scaleRange;
					objetoGrafica.yAxis1Name += nuevoNombre;
					break;
				case ('y2'):
					objetoGrafica.yAxis2ScaleRange = scaleRange;
					objetoGrafica.yAxis2Name += nuevoNombre;
					break;
				case ('y3'):
					objetoGrafica.yAxis3ScaleRange = scaleRange;
					objetoGrafica.yAxis3Name += nuevoNombre;
					break;
				case ('y4'):
					objetoGrafica.yAxis4ScaleRange = scaleRange;
					objetoGrafica.yAxis4Name += nuevoNombre;
			}
		}
	}

	objetoGrafica.asociarLinea(objetoLinea);
}