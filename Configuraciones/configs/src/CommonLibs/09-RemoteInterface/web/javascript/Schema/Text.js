class Text {
	constructor(position, angle, value) {
		const pos = eval(position);
		this.posX = pos[0];
		this.posY = pos[1];
		this.angle = eval(angle);

		//construccion del elemento Text
		this.elementoText = document.createElement("DIV");
        
        this.elementoText.style = `
            -webkit-touch-callout: none;
            -webkit-user-select: none;
            -khtml-user-select: none;
            -moz-user-select: none;
                -ms-user-select: none;
                    user-select: none;
        `;
        this.elementoText.style.position = "absolute";
		this.elementoText.style.left = `${this.posX}%`;
        this.elementoText.style.top = `${this.posY}%`;
        this.elementoText.style.transform = `rotate(-${this.angle}deg)`;
        this.elementoText.style.zIndex = 1;

        this.elementoText.innerHTML = value;
	}
}
