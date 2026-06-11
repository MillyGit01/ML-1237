class ProgressBar {
	constructor(name, id, position, size, angle = 0, max) {
		this.name = name;
		this.id = id;
		const pos = eval(position);
		this.posX = pos[0];
		this.posY = pos[1];
		const tam = eval(size);
		this.tamX = tam[0];
		this.tamY = tam[1];
        this.angle = eval(angle);
        this.max = max;


		//construccion del elemento ProgressBar
        this.elementoProgressBar = document.createElement("DIV");
        this.elementoProgressBar.style.position = "absolute";
		this.elementoProgressBar.style.left = `${this.posX}%`;
		this.elementoProgressBar.style.top = `${this.posY}%`;
		this.elementoProgressBar.style.width = `${this.tamX}%`;
        this.elementoProgressBar.style.height = `${this.tamY}%`;
        this.elementoProgressBar.style.transform = `rotate(-${this.angle}deg)`;		
        this.elementoProgressBar.style.zIndex = 1;
        const divIntermedio = document.createElement("DIV");
        this.elementoProgressBar.appendChild(divIntermedio);
        divIntermedio.style.width = "100%";
        divIntermedio.style.height = "100%";
        divIntermedio.style.position = "relative";

        const label = document.createElement("LABEL"); //etiqueta que describe el input
        divIntermedio.appendChild(label);
        label.style.position = "absolute";
        label.style.top = "-25px"; //elevamos un poco
        label.style.left = "4px";
        label.innerHTML = this.name;
        
        const progressBar = document.createElement("PROGRESS");
        divIntermedio.appendChild(progressBar);
        progressBar.style.position = "absolute"
        progressBar.style.top = "0px";
        progressBar.value = 0;
        progressBar.max = this.max;
		progressBar.style.width = "100%";
        progressBar.style.height = "100%";
	}

	actualizarProgressBar(valor) {
        //Label
        const label = this.elementoProgressBar.childNodes[0].childNodes[0];
        label.innerHTML = this.name + ": " + valor + " / " + this.max;

        //ProgressBar
        const progressBar = this.elementoProgressBar.childNodes[0].childNodes[1];
        progressBar.value = valor;
	}
}
