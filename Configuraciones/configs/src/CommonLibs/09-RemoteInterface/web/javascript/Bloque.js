class Bloque {
	constructor() {
		//this.señalIndependiente = null;
		this.señalesIndependientes = [];
		this.señalesDependientes = [];
		this.señalesXY = [];
	}

	nuevaSeñalDependiente(señal) {
		this.señalesDependientes.push(señal);
	}

	nuevaSeñalIndependiente(señal) {
		this.señalesIndependientes.push(señal);
	}

	nuevaSeñalXY(señal) {
		this.señalesXY.push(señal);
	}
	/*
	set setSeñalIndependiente(señal) {
		this.señalIndependiente = señal;
	}
	*/

	graficarBloque(datetime) {
		let graficasAPintar = [];
		let tablasAPintar = [];
		//hay que buscar la linea que coincida con las señales que tenemos
		for (let i = 0; i < this.señalesDependientes.length; i++) {
			//navegamos por todos los objetosGrafica
			for (let j = 0; j < objetosGrafica.length; j++) {
				const objetoGrafica = objetosGrafica[j];
				//recorremos todas las lineas
				const lineas = objetoGrafica.objetosLinea;
				for (let k = 0; k < lineas.length; k++) {
					//vemos si coincide la señal con la linea
					if (lineas[k].yId == this.señalesDependientes[i].id) {
						for (let m = 0; m < this.señalesIndependientes.length; m++) {
							if (this.señalesIndependientes[m].id == lineas[k].xId) { //buscamos la señal que nos de las X
								//incorporar puntos de la linea al objeto grafica...
								const x = this.señalesIndependientes[m].valores;
								const y = this.señalesDependientes[i].valores;
								const datetimes = Array(x.length).fill(datetime);
								if (objetoGrafica.rolling == true) {
									lineas[k].adjuntarPuntos(x, y, datetimes);
								} else {
									lineas[k].nuevosPuntos(x, y, datetimes);
								}
								graficasAPintar.push(objetoGrafica);

							}
						}//acabamos de recorrer todas la señales independientes
					}
				} //acabamos de recorrer todas las lineas en la Grafica
			}	//acabamos de recorrer todos los objetosGrafica

			//recorremos todos los objetosTabla
			for (let j = 0; j < objetosTabla.length; j++) {
				const objetoTabla = objetosTabla[j];
				//recorremos todas las columnas
				for (let k = 1; k < objetoTabla.columnasObj.length; k++) {
					//vemos si coincide la señal con la columna
					if (objetoTabla.columnasObj[k].id == this.señalesDependientes[i].id) {
						//metemos los valores de la señal dependiente
						const y = this.señalesDependientes[i].valores;
						if (objetoTabla.rolling == true) {
							objetoTabla.columnasObj[k].nuevaFila(y);
						} else { //si rolling==false
							objetoTabla.columnasObj[k].setColumna = y;
						}
						//y si estamos con la ultima columna dependiente, introducimos la señal independiente. para que solo se meta una vez
						if (k == objetoTabla.columnasObj.length - 1) {
							//busca en el bloque la señal independiente correspondiente a la tabla
							let numeroDatos = 0;
							for (let m = 0; m < this.señalesIndependientes.length; m++) {
								if (this.señalesIndependientes[m].id == objetoTabla.columnasObj[0].id) {
									tablasAPintar.push(objetoTabla); //tendremos que pintar la tabla luego
									const x = this.señalesIndependientes[m].valores;
									numeroDatos = x.length;
									//crea array de repetidos datetime que acompañan a cada medida
									const datetimes = Array(x.length).fill(datetime);
									if (objetoTabla.rolling == true) {
										objetoTabla.columnasObj[0].nuevaFila(x);
										objetoTabla.datetimeColumna.nuevaFila(datetimes);
									} else {
										objetoTabla.columnasObj[0].setColumna = x;
										objetoTabla.datetimeColumna.setColumna = datetimes;
									}
								}	
							}//terminamos de buscar la señal independiente en el bloque

							// Si hay columna para el color, se mete. Si no, null...
							for (let m = 0; m < this.señalesDependientes.length; m++) {
								if (this.señalesDependientes[m].id == "rowcolor") {
									//metemos los valores de la señal dependiente
									const y = this.señalesDependientes[m].valores;
									if (objetoTabla.rolling == true) {
										objetoTabla.columnasObj[-1].nuevaFila(y); // Almacenamos los colores en una columna secreta
									} else { //si rolling==false
										objetoTabla.columnasObj[-1].setColumna = y;
									}
									break;
								} else if (m == this.señalesDependientes.length) {
									// Si no hay columna con los colores de cada fila, se llena todo de nulls
									const y = Array(numeroDatos).fill(null);
									if (objetoTabla.rolling == true) {
										objetoTabla.columnasObj[-1].nuevaFila(y); // Almacenamos los colores en una columna secreta
									} else { //si rolling==false
										objetoTabla.columnasObj[-1].setColumna = y;
									}
								}
							}
						}
					}
				}//acabamos de recorrer las columnas de la tabla
//				objetoTabla.dibujarTabla(); //usa mi html
				//objetoTabla.enlazarConDiv(); //usa plotly

			}//acabamos de recorrer todos los objetosTabla

			//recorremos todos los objetosSchema
			for (let j = 0; j < objetosSchema.length; j++) {
				const objetoSchema = objetosSchema[j];
				//recorremos todos los data
				for (let k = 0; k < objetoSchema.objetosData.length; k++) {
					//vemos si coincide la señal con el data
					if (objetoSchema.objetosData[k].id == this.señalesDependientes[i].id) {
						const valor = this.señalesDependientes[i].valores[0]; //cogemos solo un valor
						objetoSchema.objetosData[k].valor = valor;
						objetoSchema.objetosData[k].actualizarData();
					}
				}//acabamos de recorrer todos los data

				//recorremos todos los textData
				for (let k = 0; k < objetoSchema.objetosTextData.length; k++) {
					//vemos si coincide la señal con el textData
					if (objetoSchema.objetosTextData[k].id == this.señalesDependientes[i].id) {
						const valor = this.señalesDependientes[i].valores[0]; //cogemos solo un valor
						objetoSchema.objetosTextData[k].valor = valor;
						objetoSchema.objetosTextData[k].actualizarTextData();
					}	

				}//acabamos de recorrer todos los textData

				//recorremos todos los progressBar
				for (let k = 0; k < objetoSchema.objetosProgressBar.length; k++) {
					//vemos si coincide la señal con el progressBar
					if (objetoSchema.objetosProgressBar[k].id == this.señalesDependientes[i].id) {
						const valor = this.señalesDependientes[i].valores[0]; //cogemos solo un valor
						objetoSchema.objetosProgressBar[k].actualizarProgressBar(valor);
					}
				}//acabamos de recorrer todos los progressBar

			}//acabamos de recorrer todos los objetosSchema

			//recorremos todos los objetosLog
			for (let j = 0; j < objetosLog.length; j++) {
				const objetoLog = objetosLog[j];
				//recorremos todos los register
				for (let k = 0; k < objetoLog.objetosRegister.length; k++) {
					//vemos si coincide la señal con el register
					const register = objetoLog.objetosRegister[k];
					if (register.id == this.señalesDependientes[i].id) {
						for (let m = 0; m < this.señalesDependientes[i].valores.length; m++) {
							const stringLog = this.señalesDependientes[i].valores[m];
							// Vamos a hackear aquí, descubrir datetime separando stringLog por \n
							const log = stringLog.split("\n")[0];
							const datetimeHack = stringLog.split("\n")[1];
							if (datetimeHack == undefined) {
								objetoLog.nuevoLog(stringLog, register.type, datetime);	
							} else {
								objetoLog.nuevoLog(log, register.type, datetimeHack);
							}
						}
					}
				}//acabamos de recorrer todos los register
			}//acabamos de recorrer todos los objetosLog

			//recorrer dentro de los modales de LOG...
			if (modalError != null) {
				for (let j = 0; j < modalError.objetosRegistro.length; j++) {
					const idRegistro = modalError.objetosRegistro[j].id;
					if (idRegistro == this.señalesDependientes[i].id) {
						for (let k = 0; k < this.señalesDependientes[i].valores.length; k++) {
							const stringLog = this.señalesDependientes[i].valores[k];
							if (stringLog.split("\n").length == 1) {  // Deducimos el datetime con la llegada del mensaje
								modalError.nuevoError(datetime, stringLog);
							} else {
								const errorStr = stringLog.split("\n")[0];
								const datetimeLog = stringLog.split("\n")[1];
								const disableShowDialog = stringLog.split("\n")[2];
								if (disableShowDialog == "false") {
									modalError.nuevoError(datetimeLog, errorStr);
								}
							}
						}
					}
				}
				for (let j = 0; j < modalWarning.objetosRegistro.length; j++) {
					const idRegistro = modalWarning.objetosRegistro[j].id;
					if (idRegistro == this.señalesDependientes[i].id) {
						for (let k = 0; k < this.señalesDependientes[i].valores.length; k++) {
							const stringLog = this.señalesDependientes[i].valores[k];
							if (stringLog.split("\n").length == 1) {
								modalWarning.nuevoWarning(datetime, stringLog);
							} else {
								const warningStr = stringLog.split("\n")[0];
								const datetimeLog = stringLog.split("\n")[1];
								const disableShowDialog = stringLog.split("\n")[2];
								if (disableShowDialog == "false") {
									modalWarning.nuevoWarning(datetimeLog, warningStr);
								}
							}
						}
					}
				}
				for (let j = 0; j < modalStatus.objetosRegistro.length; j++) {
					const idRegistro = modalStatus.objetosRegistro[j].id;
					if (idRegistro == this.señalesDependientes[i].id) {
						for (let k = 0; k < this.señalesDependientes[i].valores.length; k++) {
							const stringLog = this.señalesDependientes[i].valores[k];
							if (stringLog.split("\n").length == 1) {
								modalStatus.nuevoStatus(datetime, stringLog);
							} else {
								const statusStr = stringLog.split("\n")[0];
								const datetimeLog = stringLog.split("\n")[1];
								const disableShowDialog = stringLog.split("\n")[2];
								const booleano = disableShowDialog == "false";
								if (disableShowDialog == "false") {
									modalStatus.nuevoStatus(datetimeLog, statusStr);
								}
							}
						}						
					}
				}
			}//dejamos de recorrer los modales log
		
		}//acabamos de recorrer todas las señales dependientes


		//recorremos todas las señales XY
		for (let i = 0; i < this.señalesXY.length; i++) {
			//navegamos por todos los objetosGraficaXY
			for (let j = 0; j < objetosGraficaXY.length; j++) {
				const objetoGraficaXY = objetosGraficaXY[j];
				//recorremos todas las lineasXY
				const lineasXY = objetoGraficaXY.objetosLinea;
				for (let k = 0; k < lineasXY.length; k++) {
					//vemos si coincide la señal con la linea
					if (lineasXY[k].id == this.señalesXY[i].id) {
						//incorporar puntos de la linea al objeto grafica...
						let x = this.señalesXY[i].valoresX;
						let y = this.señalesXY[i].valoresY;
						//hacer la conversion de polares a cartesianas si llegan las coordenas en formato polar
						if (lineasXY[k].polar == true) { //x: radio, y: angulo
							for (let m = 0; m < x.length; m++) {
								const radio = x[m];
								const angulo = y[m];
								x[m] = Math.cos(angulo) * radio;
								y[m] = Math.sin(angulo) * radio;
							}
						}
						const datetimes = Array(x.length).fill(datetime);
						if (objetoGraficaXY.rolling == true) {
							lineasXY[k].adjuntarPuntos(x, y, datetimes);
						} else {
							lineasXY[k].nuevosPuntos(x, y, datetimes);
						}
						graficasAPintar.push(objetoGraficaXY);

					}
				} //acabamos de recorrer todas las lineas en la GraficaXY
			}	//acabamos de recorrer todos los objetosGraficaXY

			//recorremos tablas XY
			for (let j = 0; j < objetosTablaXY.length; j++) {
				const objetoTablaXY = objetosTablaXY[j];
				if (objetoTablaXY.idSignal == this.señalesXY[i].id) {
					//vigilar si nos llegan las coordenadas en cartesianas o polares
					let x = [];
					let y = [];
					let r = [];
					let theta = [];
					if (objetoTablaXY.polar == false) { //lo introducimos como cartesianas
						x = this.señalesXY[i].valoresX;
						y = this.señalesXY[i].valoresY;
						for (let k = 0; k < x.length; k++) {
							const polares = cartesianToPolar(x[k], y[k]);
							r[k] = polares[0];
							theta[k] = polares[1];
						}
					} else { //si nos llegan las coordenadas ya en polares
						r = this.señalesXY[i].valoresX;
						theta = this.señalesXY[i].valoresY;
						for (let k = 0; i < r.length; i++) {
							const radio = r[k];
							const angulo = theta[k];
							x[k] = Math.cos(angulo) * radio;
							y[k] = Math.sin(angulo) * radio;
						}
					}
					//crea array de repetidos datetime que acompañan a cada medida, util luego para el CSV
					const datetimes = Array(x.length).fill(datetime);
					if (objetoTablaXY.rolling == true) {
						objetoTablaXY.datetimeColumna.nuevaFila(datetimes);
						objetoTablaXY.columnasObj[0].nuevaFila(x);
						objetoTablaXY.columnasObj[1].nuevaFila(y);
						objetoTablaXY.columnasObj[2].nuevaFila(r);
						objetoTablaXY.columnasObj[3].nuevaFila(theta);
					} else { //si rolling==false
						objetoTablaXY.datetimeColumna.nuevaFila(datetimes);
						objetoTablaXY.columnasObj[0].setColumna = x;
						objetoTablaXY.columnasObj[1].setColumna = y;
						objetoTablaXY.columnasObj[2].setColumna = r;
						objetoTablaXY.columnasObj[3].setColumna = theta;
					}
					tablasAPintar.push(objetoTablaXY); //tendremos que pintar la tabla luego
				}
			}


		}//acabamos de recorrer todas las señales XY

		return [graficasAPintar, tablasAPintar];

	}//fin graficarBloque()



}//fin Bloque


//funcion auxiliar, la meto aqui porque el navegador de qt me estaba dando problemas con los export...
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