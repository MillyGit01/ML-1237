class Part {
    constructor(partId, schemaId) {
        this.partId = partId;
        this.schemaId = schemaId;
        const partAntiguo = document.getElementById(partId + "element");
        if (partAntiguo != null || partAntiguo != undefined) {
            partAntiguo.remove(); //eliminamos el antiguo part que había
        }
        this.elementoPart = document.createElement("DIV");
        this.elementoPart.id = partId + "element"; // y ya creamos uno nuevo
        this.elementoPart.style.position = "absolute";
        this.elementoPart.style.top = "0%";
        this.elementoPart.style.left = "0%";
        this.elementoPart.style.width = "100%";
        this.elementoPart.style.height = "100%";
        this.elementoPart.style.zIndex = 1;
        this.divIntermedio = document.createElement("DIV");
        this.elementoPart.appendChild(this.divIntermedio);
        this.divIntermedio.style.position = "relative";
        this.divIntermedio.style.top = "0%";
        this.divIntermedio.style.left = "0%";
        this.divIntermedio.style.width = "100%";
        this.divIntermedio.style.height = "100%";
    }

    asociarASchema() {
        //buscamos el Schema 
        for (let i = 0; i < objetosSchema.length; i++) {
            const schema = objetosSchema[i];
            if (this.schemaId == schema.id) {
                schema.elementoSchema.appendChild(this.elementoPart);
                break;
            }
        }
    }

    dibujarDefectoRectangular(x, y, deltaX, deltaY, color, defectId = -1, labelText = "", labelColor = "red") {
        const rectangulito = document.createElement("DIV");
        this.divIntermedio.appendChild(rectangulito);
        rectangulito.style.position = "absolute";
        rectangulito.style.top = `${y-deltaY/2}%`;
        rectangulito.style.left = `${x-deltaX/2}%`;
        rectangulito.style.width = `${deltaX}%`;
        rectangulito.style.height = `${deltaY}%`;
        // rectangulito.style.backgroundColor = "black";  // Se pensó en poner un punto negro en un principio. Lo dejo comentado.

        const rectangulazo = document.createElement("DIV");
        this.divIntermedio.appendChild(rectangulazo);
        rectangulazo.setAttribute('defect_id', defectId);
        rectangulazo.style.position = "absolute";
        // deltaX *= 2;
        // deltaY *= 2;
        deltaX += 0;
        deltaY += 0;
        rectangulazo.style.top = `${y-deltaY/2}%`;
        rectangulazo.style.left = `${x-deltaX/2}%`;
        rectangulazo.style.width = `${deltaX}%`;
        rectangulazo.style.height = `${deltaY}%`;
        rectangulazo.style.border = `20px solid ${color}`;

        rectangulazo.style.animationDuration = "400ms";
        rectangulazo.style.animationName = "blink";
        rectangulazo.style.animationIterationCount = "infinite";
        rectangulazo.style.animationDirection = "alternate";
        //modificar la animación en RemoteInterface.css

        const label = document.createElement("P");
        this.divIntermedio.appendChild(label);
        label.innerHTML = labelText;
        label.style.position = "absolute";
        label.style.top = `${y-deltaY/2}%`;
        label.style.left = `${x-deltaX/2 + deltaX/2 + 8}%`;
        label.style.color = labelColor;
        label.style.fontWeight = "bold";
        label.style.fontSize = "25px";
    }

    dibujarDefectoCircular(x, y, diametroX, diametroY, color, defectId = -1, labelText = "", labelColor = "red") {
        const circulito = document.createElement("DIV");
        this.divIntermedio.appendChild(circulito);
        circulito.style.position = "absolute";
        circulito.style.top = `${y-diametroY/2}%`;
        circulito.style.left = `${x-diametroX/2}%`;
        circulito.style.width = `${diametroX}%`;
        circulito.style.height = `${diametroY}%`;
        circulito.style.borderRadius = "100%";
        //circulito.style.backgroundColor = "black";  // Se pensó en poner un punto negro en un principio. Lo dejo comentado.

        const circulazo = document.createElement("DIV");
        this.divIntermedio.appendChild(circulazo);
        circulazo.setAttribute('defect_id', defectId);
        circulazo.style.position = "absolute";
        diametroX *= 2;
        diametroY *= 2;
        circulazo.style.top = `${y-diametroY/2}%`;
        circulazo.style.left = `${x-diametroX/2}%`;
        circulazo.style.width = `${diametroX}%`;
        circulazo.style.height = `${diametroY}%`;
        circulazo.style.border = `3px solid ${color}`;
        circulazo.style.borderRadius = "100%";

        circulazo.style.animationDuration = "400ms";
        circulazo.style.animationName = "blink";
        circulazo.style.animationIterationCount = "infinite";
        circulazo.style.animationDirection = "alternate";
        //modificar la animación en RemoteInterface.css

        const label = document.createElement("P");
        this.divIntermedio.appendChild(label);
        label.innerHTML = labelText;
        label.style.position = "absolute";
        label.style.top = `${y-diametroY/2}%`;
        label.style.left = `${x-diametroX/2 + diametroX/2 + 3}%`;
        label.style.color = labelColor;
        label.style.fontWeight = "bold";
    }
}