class TextData {
	constructor(name, id, position, size, angle = 0) {
		this.name = name;
		this.id = id;
		const pos = eval(position);
		this.posX = pos[0];
		this.posY = pos[1];
		const tam = eval(size);
		this.tamX = tam[0];
		this.tamY = tam[1];
		this.angle = eval(angle);

		//construccion del elemento TextData
		this.elementoTextData = document.createElement("DIV");
        this.elementoTextData.classList.add("w3-hover-shadow");
        
        this.elementoTextData.style.position = "absolute";
		this.elementoTextData.style.left = `${this.posX}%`;
		this.elementoTextData.style.top = `${this.posY}%`;
		this.elementoTextData.style.width = `${this.tamX}%`;
		this.elementoTextData.style.height = `${this.tamY}%`;
		this.elementoTextData.style.zIndex = 1;
	}

    crearTextData() {
        const divIntermedio = document.createElement("DIV");
		this.elementoTextData.appendChild(divIntermedio);
		divIntermedio.style.position = "relative";
		divIntermedio.style.width = "100%";
		divIntermedio.style.height = "100%";

		const label = document.createElement("LABEL"); //etiqueta que describe el textData
		divIntermedio.appendChild(label);
		label.style.position = "absolute";
		label.style.top = "-25px";
		label.style.left = "4px";
		label.innerHTML = this.name;

		this.inputTextData = document.createElement("INPUT");
		divIntermedio.appendChild(this.inputTextData);
		this.inputTextData.style.position = "absolute";
		this.inputTextData.style.top = "0px";
		this.inputTextData.style.width = "100%";
		this.inputTextData.style.height = "100%";
        this.inputTextData.title = this.name;
        this.inputTextData.classList.add("inputSchema");
        this.inputTextData.setAttribute('readonly', true);
	}
	
	updateEnabled(enabled) {
		if (enabled != undefined) {
			if (enabled) {
				this.activarTextData();
			} else {
				this.desactivarTextData();
			}
		}
	}

	actualizarTextData() {
		this.inputTextData.value = this.valor;
    }

	reajustarTextData() { //reajusta el tamaño de las fuentes de acuerdo con la altura del elemento data
		const alturaTextData = this.inputTextData.clientHeight;
        this.inputTextData.style.fontSize = alturaTextData * 0.5 + "px";
	}
}
