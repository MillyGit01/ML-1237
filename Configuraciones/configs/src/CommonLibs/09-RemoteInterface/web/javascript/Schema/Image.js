class Image {
	constructor(id, src) {
		this.id = id;
		this.src = src;

		//construccion del elemento Text
		this.elementoImage = document.createElement("IMG");
        
        this.elementoImage.style = `
            -webkit-touch-callout: none;
            -webkit-user-select: none;
            -khtml-user-select: none;
            -moz-user-select: none;
                -ms-user-select: none;
                    user-select: none;
        `;
        this.elementoImage.src = src;
        this.elementoImage.style.position = "absolute";
		this.elementoImage.style.left = `0%`;
        this.elementoImage.style.top = `0%`;
        this.elementoImage.style.width = "100%";
        this.elementoImage.style.height = "100%";
        this.elementoImage.style.display = "none";

        this.elementoImage.style.zIndex = 0;
    }
    
    setDisplay(display) {
        if (display) {
            this.elementoImage.style.display = "block";
        } else  {
            this.elementoImage.style.display = "none";
        }
    }
}
