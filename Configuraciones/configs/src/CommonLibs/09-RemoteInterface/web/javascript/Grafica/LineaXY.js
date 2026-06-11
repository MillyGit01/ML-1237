class LineaXY {
	constructor(name, id, color = undefined, length = undefined, polar = false, unitsX = undefined, unitsY = undefined) {
		this.name = name;
		this.id = id; //TODO, ligar los ids con la configuracion de señales
		this.color = color;
		this.length = length;
		this.datetimes = [];
		this.x = [0];
		this.y = [0];
		this.r = [0];
		this.theta = [0];
		this.nuevosX = [0];//buffer para cuando la grafica es rolling
		this.nuevosY = [0];//buffer para cuando la grafica es rolling
        this.unitsX = unitsX; //'mm' o lo que sea
		this.unitsY = unitsY;
		this.polar = polar;
		this.yaxis = 'y1';//indica el eje que marca la linea
		this.mode = 'markers';//lines, lines+markers, markers
		this.lineColor = color;//'rgb(255, 255, 255)';
		this.markerColor = color;//'rgb(255, 255, 255)';
		this.ordenEnGrafica = 0; //hay que asignarle un numerito de orden a la linea conforme se mete en la grafica. útil para extend traces
	}

	quitarPuntoAntiguo() {
		//elimina el primer punto
		if (this.x.length > 1) {
			this.x.shift();
			this.y.shift();
		}
	}

	adjuntarPuntos(nuevoX, nuevoY, datetimes = undefined) { //usaremos esto cuando la grafica es rolling
		this.nuevosX = nuevoX;
		this.nuevosY = nuevoY;
		if (this.nuevosX.length > this.length) {
			this.nuevosX = this.nuevosX.slice(this.nuevosX.length-this.length, this.nuevosX.length);
			this.nuevosY = this.nuevosY.slice(this.nuevosY.length-this.length, this.nuevosY.length);
		}

		this.x.push(...nuevoX);
		this.y.push(...nuevoY);
		this.datetimes.push(...datetimes); //estoy suponiendo que datetimes está definido
		if (this.x.length > this.length) {
			this.x = this.x.slice(this.x.length-this.length, this.x.length);
			this.y = this.y.slice(this.y.length-this.length, this.y.length);
			this.datetimes = this.datetimes.slice(this.datetimes.length-this.length, this.datetimes.length);
		}
	}

	nuevosPuntos(x, y, datetimes = undefined) { //usamos esto cuando la grafica no es rolling
		this.x = x;
		this.y = y;
		this.datetimes = datetimes;

		if (this.x.length > this.length) {
			this.x = this.x.slice(this.x.length-this.length, this.x.length);
			this.y = this.y.slice(this.y.length-this.length, this.y.length);
			this.datetimes = this.datetimes.slice(this.datetimes.length-this.length, this.datetimes.length);
		}
	}

	set setOrden(orden) {
		this.ordenEnGrafica = orden;
	}

	set setMode(mode) {
		this.mode = mode;
	}

	set setMarkerColor(color) {
		this.markerColor = color;
	}

	get getLineaXY() {
		const linea = {
			x: this.x,
			y: this.y, //cuidado, tenemos aqui punteros a this.x y this.y...
			type: 'line',
			mode: this.mode,
			name: this.name,
			line: {
				color: this.lineColor
			},
			marker: {
				color: this.markerColor
			},
			yaxis: this.yaxis
		}
		return linea;
	}
	get getLineaRT() {
		const linea = {
			x: this.theta,
			y: this.r, //cuidado, tenemos aqui punteros a this.r y this.theta...
			type: 'line',
			mode: this.mode,
			name: this.name,
			line: {
				color: this.lineColor
			},
			marker: {
				color: this.markerColor
			},
			yaxis: this.yaxis
		}
		return linea;
	}
}
