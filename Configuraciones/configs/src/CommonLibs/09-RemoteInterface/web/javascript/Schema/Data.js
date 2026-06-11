class Data {
	constructor(name, id, position, size, angle = 0, colorInRange = undefined, colorOutRange = undefined, tolMin = -999, tolMax = 999, nominalValue = undefined, symbol = "↔") {
		this.name = name;
		this.id = id;
		const pos = eval(position);
		this.posX = pos[0];
		this.posY = pos[1];
		const tam = eval(size);
		this.tamX = tam[0];
		this.tamY = tam[1];
		this.angle = eval(angle);
		this.units = "";
		this.colorInRange = colorInRange;
		if (colorInRange == undefined || colorInRange == "") {
			this.colorInRange = 'rgb(76,175,80)';
		}
		this.colorOutRange = colorOutRange;
		if (colorOutRange == undefined || colorOutRange == "") {
			this.colorOutRange = 'rgb(244,67,54)';
		}
		this.symbol = symbol; //simbolo que ilustra el tipo de la cota: planitud, concentricidad, diametro, etc...
		this.color = "rgb(200,200,200)"; //cajetin gris cuando aun no recibio ninguna medida
		this.valor = '';
		this.toleranciaMin = tolMin; //si el valor de la celda está fuera de este rango, consideramos pintarla con colorOutRange 
		this.toleranciaMax = tolMax;
		this.nominalValue = nominalValue;
		if (nominalValue == undefined || nominalValue == "") {
			this.nominalValue = (tolMin+tolMax) / 2;
		}

		//construccion del elemento Data
		this.elementoData = document.createElement("DIV");
		this.elementoData.style.zIndex = 1;

		this.elementoData.classList.add("w3-hover-shadow");
		this.elementoData.title =
`${this.name}:
	${traductor.GetText('message-data-title-tol-min')}: ${this.toleranciaMin +  " " + this.units}
	${traductor.GetText('message-data-title-nominal')}: ${this.nominalValue + " " + this.units}
	${traductor.GetText('message-data-title-tol-max')}: ${this.toleranciaMax +  " " + this.units}`;
		this.elementoData.style = `
			position:absolute;
			left:${this.posX}%;
			top:${this.posY}%;
			width:${this.tamX}%;
		  	height:${this.tamY}%;
			transform:rotate(-${this.angle}deg);
			background-color: white;
			border-radius: 10px;
			border: 2px solid grey;
			display: table;
			white-space: nowrap;
			text-align: center;
		`;

		this.elementoSimbolo = document.createElement("DIV");
		if (this.symbol != undefined && this.symbol != '') {
			this.elementoData.appendChild(this.elementoSimbolo);
			this.elementoSimbolo.style = `
			padding-left: 5px;
			padding-right: 5px;
			display: table-cell;
			vertical-align: middle;
			border-right: 2px solid grey;
			font-size: 20px;
		`
			this.elementoSimbolo.innerHTML = this.symbol;
		}

		const elementoCota = document.createElement("DIV");
		this.elementoData.appendChild(elementoCota);
		elementoCota.style = `
			display: table-cell;
			vertical-align: middle;
			padding-left: 10px;
			padding-right: 10px;
		`;
		const contenedorCota = document.createElement("DIV");
		elementoCota.appendChild(contenedorCota);
		contenedorCota.style.position = "relative";

		this.elementoValorCota = document.createElement("SPAN"); //este elemento muestra el valor actual del data
		contenedorCota.appendChild(this.elementoValorCota);
		this.elementoValorCota.style.fontSize = "20px";
		this.elementoValorCota.innerHTML = "---";

		this.elementoSuperIndice = document.createElement("DIV"); //superindice indicando desviacion con valor nominal
		contenedorCota.appendChild(this.elementoSuperIndice);
		this.elementoSuperIndice.style = `
			position: absolute;
			left: 50%;
			top: -10px;
			font-size: 25%;
		`;

		this.elementoBarra = document.createElement("DIV"); //barra que muestra graficamente la desviacion
		contenedorCota.appendChild(this.elementoBarra);
		this.elementoBarra.style = `
			position: absolute;
			width: 100%;
			bottom: -5px;
		`;
		const fondoBarra = document.createElement("DIV"); //simplemente fondo gris
		this.elementoBarra.appendChild(fondoBarra);
		fondoBarra.style = `
			position: absolute;
			width: 100%;
			height: 3px;
			background-color: #ccc;
		`;
		this.elementoDesviacion = document.createElement("DIV"); //cacho que muestra la desviacion, estara en verde o rojo
		this.elementoBarra.appendChild(this.elementoDesviacion);
		this.elementoDesviacion.style = `
			position: absolute;
			background-color: #ccc;
			left: 50%;
			width: 0%;
			height: 3px;
		`;
		this.elementoNominalBarra = document.createElement("DIV");
		this.elementoBarra.appendChild(this.elementoNominalBarra);
		this.elementoNominalBarra.style = `
			position: absolute;
			top: -2px;
			left: 50%;
			height: 8px;
			width: 2px;
			background-color: black;
		`;


	}

	actualizarData() {
		this.elementoData.title =	
`${this.name}:
	${traductor.GetText('message-data-title-tol-min')}: ${this.toleranciaMin +  " " + this.units}
	${traductor.GetText('message-data-title-nominal')}: ${this.nominalValue + " " + this.units}
	${traductor.GetText('message-data-title-tol-max')}: ${this.toleranciaMax +  " " + this.units}`;

		if (this.nominalValue == undefined || this.nominalValue > this.toleranciaMax || this.nominalValue < this.toleranciaMin) {
			//si el creador de la interfaz remota no define un valor nominal
			this.nominalValue = (this.toleranciaMax + this.toleranciaMin) / 2;
		}

		this.elementoNominalBarra.style.left = (this.nominalValue - this.toleranciaMin) / (this.toleranciaMax - this.toleranciaMin) * 100 + "%";

		let valorDesviacion = this.valor - this.nominalValue;
		const parteDecimal = this.valor.toString().split(".")[1];
		let numeroDecimales = 0;
		if (parteDecimal != undefined && parteDecimal != null) {
			numeroDecimales = parteDecimal.length;
		}
		valorDesviacion = Math.round(valorDesviacion * Math.pow(10, numeroDecimales)) / Math.pow(10, numeroDecimales); //quitamos decimales de exceso
		if (valorDesviacion >= 0) { valorDesviacion = "+" + valorDesviacion; }
		this.elementoSuperIndice.innerHTML = `(${valorDesviacion})`;


		if (this.valor > this.toleranciaMax || this.valor < this.toleranciaMin) {
			//LA MEDIDA ESTA FUERA
			this.color = this.colorOutRange;

			this.elementoData.style.border = `2px solid ${this.color}`;
			this.elementoData.style.backgroundColor = this.color;
			this.elementoValorCota.style.color = "white";
			this.elementoSuperIndice.style.color = "white";
			this.elementoSimbolo.style.color = "white";
			this.elementoSimbolo.style.borderRight = "2px solid white";

			if (this.valor < this.nominalValue) {
				this.elementoDesviacion.style.width = (this.nominalValue - this.toleranciaMin) / (this.toleranciaMax - this.toleranciaMin) * 100 + "%";
				this.elementoDesviacion.style.left = "0%";
			} else {
				this.elementoDesviacion.style.width = (this.toleranciaMax - this.nominalValue) / (this.toleranciaMax - this.toleranciaMin) * 100 + "%";
				this.elementoDesviacion.style.left = (this.nominalValue - this.toleranciaMin) / (this.toleranciaMax - this.toleranciaMin) * 100 + "%";
			}
			this.elementoDesviacion.style.backgroundColor = "rgb(255, 0, 0)";//this.color;
		} else {
			//LA MEDIDA ESTA DENTRO
			this.color = this.colorInRange;
			this.elementoData.style.border = `2px solid ${this.color}`;
			this.elementoData.style.backgroundColor = "white";
			this.elementoValorCota.style.color = this.color;
			this.elementoSuperIndice.style.color = "black";
			this.elementoSimbolo.style.color = "black";
			this.elementoSimbolo.style.borderRight = `2px solid ${this.color}`;

			if (this.valor < this.nominalValue) {
				this.elementoDesviacion.style.width = (this.nominalValue - this.valor) / (this.toleranciaMax - this.toleranciaMin) * 100 + "%";
				this.elementoDesviacion.style.left = (this.valor - this.toleranciaMin) / (this.toleranciaMax - this.toleranciaMin) * 100 + "%";
			} else {
				this.elementoDesviacion.style.width = (this.valor - this.nominalValue) / (this.toleranciaMax - this.toleranciaMin) * 100 + "%";
				this.elementoDesviacion.style.left = (this.nominalValue - this.toleranciaMin) / (this.toleranciaMax - this.toleranciaMin) * 100 + "%";
			}
			this.elementoDesviacion.style.backgroundColor = "rgb(0, 255, 0)";//this.color;
		}
		const displayValor = this.valor + ' ' + this.units;


		this.elementoValorCota.innerHTML = displayValor;
	}

	reajustarData() { //reajusta el tamaño de las fuentes de acuerdo con la altura del elemento data
		const alturaData = this.elementoData.clientHeight;
		this.elementoValorCota.style.fontSize = alturaData * 0.4 + "px";
		this.elementoSimbolo.style.fontSize = alturaData * 0.4 + "px";
		this.elementoSuperIndice.style.fontSize = alturaData * 0.2 + "px";

		this.elementoSuperIndice.style.top = - alturaData * 0.15 + 2 + "px";
		this.elementoBarra.style.bottom = - alturaData * 0.05 + 5 + "px";


		//probando con lineHeight tambien
		/*
		this.elementoValorCota.style.lineHeight = alturaData * 0.4 + "px";
		this.elementoSimbolo.style.lineHeight = alturaData * 0.4 + "px";
		this.elementoSuperIndice.style.lineHeight = alturaData * 0.2 + "px";
		*/
	}
}
