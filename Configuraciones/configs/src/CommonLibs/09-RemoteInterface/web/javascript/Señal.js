class Señal {
	constructor(id, type = undefined, name = undefined, units = undefined, scaleRange = undefined, range = undefined, nominal = undefined, symbol = undefined) {
		this.id = id;
		this.valores = [];

		//para señal XY
		this.valoresX = [];
		this.valoresY = [];

		//tratamos la configuracion de la señal
		this.type = type; //0: X_SIGNAL, 1: Y_SIGNAL, 2: XY_SIGNAL
		this.name = name;
		this.units = units;
		if (type == 2) { //si es una XY_SIGNAL las unidades se describen con la string "[mm, mm]"
			this.units = this.units.slice(1, this.units.length-1);
			this.units = this.units.split(","); //creamos un array
			for (let i = 0; i < this.units.length; i++) { // y le recortamos el espacio en blanco a cada elemento
				this.units[i] = this.units[i].trim();
			}
			//this.units.map( (unidades) => unidades = unidades.trim() ); 
		}
		this.scaleRange = eval(scaleRange); // "[min, max]" o [minX, maxX, minY, maxY] si es XY_SIGNAL
		this.range = eval(range); // "[min, max]" o [minX, maxX, minY, maxY] si es XY_SIGNAL
		this.nominal = eval(nominal); //aqui nos llega una string y la convertimos directamente a numero
		this.symbol = symbol;

	}

	nuevoValor(valor) {
		this.valores.push(valor);
	}

	nuevoValorXY(valorX, valorY) {
		this.valoresX.push(valorX);
		this.valoresY.push(valorY);
	}

}
