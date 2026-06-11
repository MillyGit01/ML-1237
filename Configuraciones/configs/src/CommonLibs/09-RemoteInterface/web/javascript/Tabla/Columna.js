class Columna {
	constructor (name, id, length = undefined, colorInRange = undefined, colorOutRange = undefined, individualCellColor = false) {
		this.name = name;
		if (name.includes(':') || name.includes('=')) {
			console.error(`Los caracteres ':' y '=' están prohibidos como nombres en las columnas. Por favor revise la columna ${name}.`);
		}
		this.id = id;
		this.length = length;
		this.colorInRange = colorInRange;
		if (colorInRange == undefined || colorInRange == "") {
			this.colorInRange = 'rgba(76,175,80,1)';
		}
		this.colorOutRange = colorOutRange;
		if (colorOutRange == undefined || colorOutRange == "") {
			this.colorOutRange = 'rgba(244,67,54,1)';
		}
		this.individualCellColor = individualCellColor;
		this.hidden = false;  // Si la columna está marcada como hidden="true" en el .ric, entonces no se muestra. Aunque la pantalla recoge el dato siguiendo la misma estructura que las otras columnas.
		this.toleranciaMin = undefined; //si el valor de la celda está fuera de este rango, consideramos pintarla con colorOutRange 
		this.toleranciaMax = undefined;
		this.nominalValue = undefined;
		this.units = ""; //"mm" y eso
		this.y = [];
		this.ordenEnTabla = 0; //hay que asignarle un numerito de orden a la linea conforme se mete en la grafica. útil para actualizar la tabla
		this.nuevosY = []; //aqui guardo nuevos puntos, si la tabla es rolling, tendre que pintar con estos
		this.rowcolor = []; //TODO, igual prescindo de estas rowcolor...
		this.nuevosRowcolor = [];
	}

	nuevaFila(celda) { //usamos esto cuando tenemos rolling
		if (celda.length == undefined) { //si nos llega solo una celda
			this.y.push(celda);
			if (this.y.length > this.length) {
				this.eliminarFila();
			}
			this.nuevosY[0] = celda;
		} else { //si nos llega un array 
			this.y.push(...celda);
			//nos quedamos con los ultimos this.length elementos
			if (this.y.length > this.length) {
				this.y = this.y.slice(this.y.length-this.length, this.y.length);
			}
			this.nuevosY = celda;
			if (this.nuevosY.length > this.length) {
				this.nuevosY = this.nuevosY.slice(this.nuevosY.length-this.length, this.nuevosY.length);
			}
		}
	}

	eliminarFila() {
		if (this.y.length > 1) {
			this.y.shift();
		}
	}

	set setColumna(y) {
		this.y = y;
		if (this.y.length > this.length) {
			this.y = this.y.slice(this.y.length-this.length, this.y.length);
		}
	}

	set setOrden(orden) {
		this.ordenEnTabla = orden;
	}

	getColor(valor) { //devuelve el color de celda en funcion del valor
		if (this.individualCellColor == false) {
			return null;
		}
		if (Number.isNaN(Number(valor))) {
			return null;
		}
		if (this.toleranciaMin == null || this.toleranciaMax == null) {
			return null;
		}
		if (valor >= this.toleranciaMin && valor <= this.toleranciaMax) {
			return this.colorInRange;
		} else {
			return this.colorOutRange;
		}
	}
}
