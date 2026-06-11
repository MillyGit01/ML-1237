class GraficaXY {
	constructor(name, rolling, length, squareGrid) {
		this.name = name;//en principio construimos con los valores obligatorios
		this.objetosLinea = [];//arreglo de objetos linea
		this.dataCartesian = [];//arreglo que contiene las lineas listas para graficar
		this.dataPolar = []; //data para polar

		this.rolling = rolling; //true o false
		this.length = length;
		this.squareGrid = squareGrid; //si es true la escala es la misma en los dos ejes
		this.botonCSV = document.createElement("BUTTON");
		this.botonToPolar = document.createElement("BUTTON");
		this.botonToCartesian = document.createElement("BUTTON");
		this.coordinatesState = "cartesian"; //cartesian o polar

		this.layoutCartesian = {};
		this.layoutPolar = {};

		this.xAxisName = "";
		this.yAxisName = "";

        this.xAxisScaleRange = [0, 0];
		this.yAxisScaleRange = [0, 0];

		this.elementoGraficaXY = document.getElementById(this.name);
	}

	defineLayout() {
		const fuente = "Roboto"; //hay que especificar manualmente la fuente...
		//primero quitamos los 3 ultimos caracteres sobrantes " / " a los nombres de los ejes 
		//this.yAxis1Name = this.yAxis1Name.slice(0, this.yAxis1Name.length-3);
        this.layoutCartesian = {
            xaxis: {tickfont:{family:fuente},title:{text:this.xAxisName, font:{family:fuente}}, range: this.xAxisScaleRange, domain: [0, 1]  }, //indica el dominio de X, indica el rango de dibujo dentro del contenedor, no de los puntos
            yaxis: {tickfont:{family:fuente},title:{text:this.yAxisName, font:{family:fuente}}, range: this.yAxisScaleRange},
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
			/*
            legend: {
                x: 0.0,
                y: 1.15, //this.legendTop
                orientation: "h",
                font:{family:fuente}
			},*/			
		};
		if (this.squareGrid == true) { //establecemos misma escala para los dos ejes
			this.layoutCartesian.yaxis.scaleanchor = 'x';
			this.layoutCartesian.yaxis.scaleratio = 1;
		}
		//deduzco el radio maximo a partir del rango de la escala de los ejes x e y
		//vamos calculando el radio maximo de cada cuadrante r1, r2, r3 y r4
		//hasta que no descubra el maximo no aplico la raiz cuadrada
		const r1 = this.xAxisScaleRange[1]*this.xAxisScaleRange[1] + this.yAxisScaleRange[1]*this.yAxisScaleRange[1];
		const r2 = this.xAxisScaleRange[0]*this.xAxisScaleRange[0] + this.yAxisScaleRange[1]*this.yAxisScaleRange[1];
		const r3 = this.xAxisScaleRange[0]*this.xAxisScaleRange[0] + this.yAxisScaleRange[0]*this.yAxisScaleRange[0];
		const r4 = this.xAxisScaleRange[1]*this.xAxisScaleRange[1] + this.yAxisScaleRange[0]*this.yAxisScaleRange[0];
		const radioMaximo = Math.sqrt(Math.max(r1, r2, r3, r4));

		this.layoutPolar = {
            xaxis: {tickfont:{family:fuente},title:{text:"θ [rad]", font:{family:fuente}}, range: [0, 2*Math.PI], domain: [0, 1] }, //indica el dominio de X, indica el rango de dibujo dentro del contenedor, no de los puntos
            yaxis: {tickfont:{family:fuente},title:{text:`R [${this.objetosLinea[0].unitsX}]`, font:{family:fuente}}, range: [0, radioMaximo] }, //suponemos que las unidades en x e y son las mismas para las coordenadas cartesianas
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
	}

	enlazarConDiv() {
		//preparamos un contenedor dentro del contenedor existente, así controlamos bien la posicion absolute del boton CSV
		this.containerGraph = document.createElement("DIV");
		this.elementoGraficaXY.appendChild(this.containerGraph);
		this.containerGraph.id = this.name + "Container";
		this.containerGraph.style.position = "relative";
		this.containerGraph.style.width = "100%";
		this.containerGraph.style.height = "100%";

		this.dataCartesian = [];
		for (let i = 0; i < this.objetosLinea.length; i++) {
			this.dataCartesian.push(this.objetosLinea[i].getLineaXY);
		}
		Plotly.newPlot(this.name + "Container", this.dataCartesian, this.layoutCartesian, {responsive: true, displaylogo: false});
		//extirpamos el punto original pero las trazas siguen ahi para adjuntar nuevos puntos
		for (let i = 0; i < this.dataCartesian.length; i++) {
			if (this.rolling == true) {
				//le quitamos al data de cada linea sus punteros a this.x, this.y...
				this.dataCartesian[i].x = [0];
				this.dataCartesian[i].y = [0];
			}
			this.dataCartesian[i].x.shift();
			this.dataCartesian[i].y.shift();
		}
		//quitamos el primer punto (0,0)
		for (let i = 0; i < this.objetosLinea.length; i++) {
			this.objetosLinea[i].x.shift();
			this.objetosLinea[i].y.shift();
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
		this.botonCSV.onclick = function () { //descargamos el CSV de lo que haya...
            const csvArreglo = [];
			const filaTitulos = [];
			filaTitulos.push("Datetime Received");
			let maxLength = 0; //vamos a ver la linea que tenga el mayor numero de puntos

			for (let i = 0; i < objetoGrafica.objetosLinea.length; i++) {
				if (objetoGrafica.coordinatesState == "cartesian") {
					filaTitulos.push(`${objetoGrafica.objetosLinea[i].name} X [${objetoGrafica.objetosLinea[i].unitsX}]`); //componente X de la linea
					filaTitulos.push(`${objetoGrafica.objetosLinea[i].name} Y [${objetoGrafica.objetosLinea[i].unitsY}]`); //componente Y de la linea
				} else if (objetoGrafica.coordinatesState == "polar") {
					filaTitulos.push(`${objetoGrafica.objetosLinea[i].name} R [${objetoGrafica.objetosLinea[i].unitsX}]`); //componente R de la linea
					filaTitulos.push(`${objetoGrafica.objetosLinea[i].name} θ [rad]`); //componente θ de la linea
				}
				if (objetoGrafica.objetosLinea[i].x.length > maxLength) {
					maxLength = objetoGrafica.objetosLinea[i].x.length;
				}

			}
			csvArreglo.push(filaTitulos);

			
			for (let i = 0; i < maxLength; i++) { 
				const nuevaFila = [];
				for (let j = 0; j < objetoGrafica.objetosLinea.length; j++) {
					if (j == 0) { //solo metemos una vez el datetime
						nuevaFila.push(objetoGrafica.objetosLinea[j].datetimes[i]);
						//nuevaFila.push(objetoGrafica.objetosLinea[j].x[i]);
					}
					const x = objetoGrafica.objetosLinea[j].x[i];
					const y = objetoGrafica.objetosLinea[j].y[i];
					if (objetoGrafica.coordinatesState == "cartesian") {
						nuevaFila.push(x);
						nuevaFila.push(y);			
					} else if (objetoGrafica.coordinatesState == "polar") {
						let polares = "";
						if (x != undefined) {
							polares = cartesianToPolar(x,y);
						}
						nuevaFila.push(polares[0]);
						nuevaFila.push(polares[1]);
					}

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

		//boton para convertir a polares
		//dibujar un boton que nos permita convertir la grafica a polares
		//tengo que hacer un container para el boton...
		this.containerGraph.appendChild(this.botonToPolar);
		this.botonToPolar.classList.add("w3-button");
		this.botonToPolar.title = traductor.GetText('message-graphxy-topolar');
		this.botonToPolar.style.position = "absolute";
		this.botonToPolar.style.top = 4 + 38.5 + 4 + "px";
		this.botonToPolar.style.left = "4px";
		this.botonToPolar.style.width = "47px";
		this.botonToPolar.innerHTML = `∡`;//∡
		//this.botonToPolar.disabled = "true";
		//const objetoGrafica = this;
		this.botonToPolar.onclick = function () {
			//convertimos a polares cada punto
			objetoGrafica.dataPolar = [];
			for (let i = 0; i < objetoGrafica.objetosLinea.length; i++) {
				objetoGrafica.objetosLinea[i].r = [];
				objetoGrafica.objetosLinea[i].theta = [];
				for (let j = 0; j < objetoGrafica.objetosLinea[i].x.length; j++) {
					const x = objetoGrafica.objetosLinea[i].x[j];
					const y = objetoGrafica.objetosLinea[i].y[j];
					const polares = cartesianToPolar(x,y);					
					objetoGrafica.objetosLinea[i].r.push(polares[0]);
					objetoGrafica.objetosLinea[i].theta.push(polares[1]);
				}
				objetoGrafica.dataPolar.push(objetoGrafica.objetosLinea[i].getLineaRT);
			}
			
			Plotly.newPlot(objetoGrafica.name + "Container", objetoGrafica.dataPolar, objetoGrafica.layoutPolar, {responsive: true, displaylogo: false});

			objetoGrafica.botonToPolar.disabled = "true";
			objetoGrafica.botonToCartesian.removeAttribute("disabled");
			objetoGrafica.coordinatesState = "polar";
		};

		//boton para convertir a cartesianas
		//dibujar un boton que nos permita convertir la grafica a cartesianas
		//tengo que hacer un container para el boton...
		this.containerGraph.appendChild(this.botonToCartesian);
		this.botonToCartesian.classList.add("w3-button");
		this.botonToCartesian.title = traductor.GetText('message-graphxy-tocartesian');
		this.botonToCartesian.style.position = "absolute";
		this.botonToCartesian.style.top = 4 + 38.5 + 4 + 38.5 + 4 + "px";
		this.botonToCartesian.style.left = "4px";
		this.botonToCartesian.style.width = "47px";
		this.botonToCartesian.innerHTML = `🞡`;
		this.botonToCartesian.disabled = "true";
		//const objetoGrafica = this;
		this.botonToCartesian.onclick = function () {
			//nos aseguramos que el dataCartesian al menos tenga bien las referencias
			for (let i = 0; i < objetoGrafica.dataCartesian.length; i++) {
				objetoGrafica.dataCartesian[i].x = [...objetoGrafica.objetosLinea[i].x];
				objetoGrafica.dataCartesian[i].y = [...objetoGrafica.objetosLinea[i].y];
			}

			Plotly.newPlot(objetoGrafica.name + "Container", objetoGrafica.dataCartesian, objetoGrafica.layoutCartesian, {responsive: true, displaylogo: false});

			objetoGrafica.botonToCartesian.disabled = "true";
			objetoGrafica.botonToPolar.removeAttribute("disabled");
			objetoGrafica.coordinatesState = "cartesian";
		};


	}

	asociarLinea(objetoLinea) {
		objetoLinea.setOrden = this.objetosLinea.length;
		this.objetosLinea.push(objetoLinea);
	}

	dibujarLineas() {
		if (this.coordinatesState == "cartesian") {
			this.botonToPolar.removeAttribute("disabled");//el boton para transformar a polar se libera
			this.botonToCartesian.disabled = "true";//no hace falta que convirtamos ya a cartesianas
		} else if (this.coordinatesState == "polar") { //viceversa
			this.botonToCartesian.removeAttribute("disabled");
			this.botonToPolar.disabled = "true";
		}

		this.botonCSV.removeAttribute("disabled");//liberamos el boton de guardar logs en csv

		if (this.rolling == false) {
			this.dataCartesian = [];
			for (let i = 0; i < this.objetosLinea.length; i++) {
				this.dataCartesian.push(this.objetosLinea[i].getLineaXY);
			}

			if (this.coordinatesState == "cartesian") {
				Plotly.react(this.name+"Container", this.dataCartesian, this.layoutCartesian, {responsive: true, displaylogo: false});
			} else if (this.coordinatesState == "polar") {
				//convertimos a polares cada punto
				this.dataPolar = [];
				for (let i = 0; i < this.objetosLinea.length; i++) {
					this.objetosLinea[i].r = [];
					this.objetosLinea[i].theta = [];
					for (let j = 0; j < this.objetosLinea[i].x.length; j++) {
						const x = this.objetosLinea[i].x[j];
						const y = this.objetosLinea[i].y[j];
						const polares = cartesianToPolar(x,y);

						this.objetosLinea[i].r.push(polares[0]);
						this.objetosLinea[i].theta.push(polares[1]);
					}
					this.dataPolar.push(this.objetosLinea[i].getLineaRT);
				}
				Plotly.react(this.name+"Container", this.dataPolar, this.layoutPolar, {responsive: true, displaylogo: false});
			}
			
		} else { //this.rolling == true
			let xTrace = [];
			let yTrace = [];
			let ordenTrace = [];
			//recorremos las lineas de la grafica y cogemos los puntos nuevos para adjuntar luego a la grafica
			for (let i = 0; i < this.objetosLinea.length; i++) { 
				const linea = this.objetosLinea[i];

				let puntosDeMas = this.dataCartesian[linea.ordenEnGrafica].x.length + linea.nuevosX.length - this.length;
				if (this.coordinatesState == "polar") {
					puntosDeMas = this.dataPolar[linea.ordenEnGrafica].x.length + linea.nuevosX.length - this.length;
				}

				if (puntosDeMas > 0) {
					for (let i = 0; i < puntosDeMas; i++) {
						if (this.coordinatesState == "cartesian") {
							if (this.dataCartesian[linea.ordenEnGrafica].x.length > 0) {
								this.dataCartesian[linea.ordenEnGrafica].x.shift();
								this.dataCartesian[linea.ordenEnGrafica].y.shift();
							} else {
								linea.nuevosX.shift();
								linea.nuevosY.shift();
							}
						} else if (this.coordinatesState == "polar") {
							if (this.dataPolar[linea.ordenEnGrafica].x.length > 0) {
								this.dataPolar[linea.ordenEnGrafica].x.shift();
								this.dataPolar[linea.ordenEnGrafica].y.shift();
							} else {
								linea.nuevosX.shift();
								linea.nuevosY.shift();
							}	
						}
					}
				}

				if (this.coordinatesState == "cartesian") {
					xTrace.push(linea.nuevosX);
					yTrace.push(linea.nuevosY);
				} else if (this.coordinatesState == "polar") {
					const copiaX = [...linea.nuevosX];
					const copiaY = [...linea.nuevosY];
					for (let j = 0; j < copiaX.length; j++) {
						const x = copiaX[j];
						const y = copiaY[j];
						const polares = cartesianToPolar(x,y);
						copiaX[j] = polares[1]; //angulo
						copiaY[j] = polares[0]; //radio
					}
					xTrace.push(copiaX);
					yTrace.push(copiaY);
				}

				ordenTrace.push(linea.ordenEnGrafica);
			}
            //extendemos la linea con lo aportado por la señal
			Plotly.extendTraces(this.name+"Container", { 
				x: xTrace, 
				y: yTrace 
			}, ordenTrace);
		}
	}

	reajustarGraficaXY() {
		this.layoutCartesian.xaxis.range = this.xAxisScaleRange;
		this.layoutCartesian.yaxis.range = this.yAxisScaleRange;
	}

	updateName(newName) {
		this.name = newName;
		this.layoutCartesian.title.text =`<b>${this.name}</b>`;
		this.layoutPolar.title.text =`<b>${this.name}</b>`;
		this.containerGraph.id = this.name + "Container";
		if (this.coordinatesState == "cartesian") {
			Plotly.newPlot(this.name + "Container", this.dataCartesian, this.layoutCartesian, {responsive: true, displaylogo: false});
		} else {
			Plotly.newPlot(this.name + "Container", this.dataPolar, this.layoutPolar, {responsive: true, displaylogo: false});
		}
	}

	clearContainer() {
		this.elementoGraficaXY.innerHTML = "";
		this.enlazarConDiv();
	}
}

function enlazarGraficasXY(xmlDoc)
{
	//queda añadirle mas caracteristicas a la grafica... (titulo de ejes, escala de cada eje)
	const graficasXML = xmlDoc.getElementsByTagName("GraphXY");
	for (let i = 0; i < graficasXML.length; i++) {
		const idGraph = graficasXML[i].getAttribute("id");
		const nameGraph = graficasXML[i].getAttribute("name");
		const rollingGraph = graficasXML[i].getAttribute("rolling").toLowerCase() == 'true';
		const lengthGraph = parseInt(graficasXML[i].getAttribute("length"));
		const squareGridGraph = graficasXML[i].getAttribute("squareGrid").toLowerCase() == 'true';
		const objetoGraficaXY = new GraficaXY(nameGraph, rollingGraph, lengthGraph, squareGridGraph);
		objetoGraficaXY.id = idGraph;
        
        const lineas = graficasXML[i].getElementsByTagName("LineXY");
        for (let j = 0; j < lineas.length; j++) {
            const nameLine = lineas[j].getAttribute("name");
            const idLine = lineas[j].getAttribute("id");
			const colorLine = ParseColor(lineas[j].getAttribute("color"));
			const polarLine = lineas[j].getAttribute("polar").toLowerCase() == 'true';
            const objetoLineaXY = new LineaXY(nameLine, idLine, colorLine, objetoGraficaXY.length, polarLine);
            objetoGraficaXY.asociarLinea(objetoLineaXY);

            //cazar señalXY que corresponde a la linea
            //quitar nombre de ejes, unidades, etc
            for (let k = 0; k < objetosSeñal.length; k++) {
                if (objetosSeñal[k].id == idLine) {
					//aplicamos el rango solo si se sobrepasa al actual
					const rangoSeñal = objetosSeñal[k].scaleRange; //[xmin, xmax, ymin, ymax]
					const rangoGraficaX = objetoGraficaXY.xAxisScaleRange; //[xmin, xmax]
					const rangoGraficaY = objetoGraficaXY.yAxisScaleRange; //[ymin, ymax]
					if (rangoSeñal[0]*rangoSeñal[0] > rangoGraficaX[0]*rangoGraficaX[0]){
						rangoGraficaX[0] = rangoSeñal[0];
					}
					if (rangoSeñal[1]*rangoSeñal[1] > rangoGraficaX[1]*rangoGraficaX[1]){
						rangoGraficaX[1] = rangoSeñal[1];
					}
					if (rangoSeñal[2]*rangoSeñal[2] > rangoGraficaY[0]*rangoGraficaY[0]){
						rangoGraficaY[0] = rangoSeñal[2];
					}
					if (rangoSeñal[3]*rangoSeñal[3] > rangoGraficaY[1]*rangoGraficaY[1]){
						rangoGraficaY[1] = rangoSeñal[1];
					}

					//aplicamos unidades, se presupone que son todas iguales
                    objetoLineaXY.unitsX = objetosSeñal[k].units[0];
                    objetoLineaXY.unitsY = objetosSeñal[k].units[1];

                    objetoGraficaXY.xAxisName = "[" + objetoLineaXY.unitsX + "]"; //TODO, ya veremos luego como queda mejor con titulos en los ejes
                    objetoGraficaXY.yAxisName = "[" + objetoLineaXY.unitsY + "]";
                }
            }
                   
        }

		objetoGraficaXY.defineLayout();
        objetosGraficaXY.push(objetoGraficaXY);
        objetoGraficaXY.enlazarConDiv();
        
	}
}

function cartesianToPolar(x, y) 
{
	const r = Math.sqrt(x*x + y*y);
	let theta = Math.atan(y/x);
	if (x < 0 && y > 0 || x < 0 && y < 0) {
		//si estamos en 2º o 3er cuadrante
		theta += Math.PI;
	} else if (x > 0 && y < 0) {
		//si estamos en 4º cuadrante
		theta += 2*Math.PI;
	}

	return [r, theta];
}