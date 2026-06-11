/**
 * Crea la distribución HTML a partir del archivo de configuración de sesión .ric
 * @param {string} xmlDoc
 * @param {Element} remoteInterface Elemento de Interfaz Remota, donde se dibuja la sesión de usuario
 */
function RemoteInterfaceRicParser(xmlDoc, remoteInterface) {
    //IMAGEN DE BACKGROUND, si existe
    const backgroundXML = xmlDoc.getElementsByTagName("BackgroundImage")[0];
    if (backgroundXML) {
        const backgroundPath = backgroundXML.getAttribute("path");
        remoteInterface.style.backgroundImage = `url('${backgroundPath}')`;
    
    
        const backgroundMosaic = backgroundXML.getAttribute("mosaic").toLowerCase() == 'true';
        if (backgroundMosaic == false) {
            //si no es mosaico
            //cargamos en un elemento la imagen para saber si alto > ancho
            const imagenBackground = document.createElement("IMG"); 
            remoteInterface.appendChild(imagenBackground);
            imagenBackground.src = backgroundPath;
            imagenBackground.onload = function() {
                if(this.width > this.height){
                    remoteInterface.style.backgroundSize = "auto 100%";
                } else {
                    remoteInterface.style.backgroundSize = "100% auto";
                }
            }
            imagenBackground.style.display = "none";
            remoteInterface.style.backgroundRepeat = "no-repeat";
            remoteInterface.style.backgroundAttachment = "fixed";
            remoteInterface.style.backgroundPosition = "center";
        }
    }

    //CABECERA, si existe. Con logo de cliente y de CIN
    const headerXML = xmlDoc.getElementsByTagName("Header")[0];
    if (headerXML) {
        const header = document.getElementById("header");
        const tituloAplicacion = document.createElement("DIV");
        tituloAplicacion.classList.add("w3-bar-item");
        tituloAplicacion.innerHTML = headerXML.childNodes[0].nodeValue;
        header.appendChild(tituloAplicacion);
    
    
        const logoCIN = document.createElement("IMG");
        logoCIN.src = headerXML.getAttribute("cinLogo");
        logoCIN.classList.add("w3-bar-item");
        logoCIN.classList.add("noSelection");
        logoCIN.ondragstart = function() { return false; };
        logoCIN.style.height = header.clientHeight + "px";
        logoCIN.style.float = "right";
        header.appendChild(logoCIN);
    
        const logoCliente = document.createElement("IMG");
        logoCliente.src = headerXML.getAttribute("clientLogo");
        logoCliente.classList.add("w3-bar-item");
        logoCliente.classList.add("noSelection");
        logoCliente.ondragstart = function() { return false; };
        logoCliente.style.height = header.clientHeight + "px";
        logoCliente.style.float = "right";
        header.appendChild(logoCliente);
        //header.style.background = "linear-gradient(rgba(255,255,255,0), #f1f1f100)";
    }
    

    const navigation = document.getElementById("navigation");
    navigation.style.position = "relative";

    const sheetsXML = xmlDoc.getElementsByTagName('Sheet');
    for (let i = 0; i < sheetsXML.length; i++) {
        const nameSheet = sheetsXML[i].getAttribute("name");
        const elementSheet = document.createElement("DIV");
        elementSheet.id = `Hoja ${i}`;
        elementSheet.classList.add("tab");
        const newNavButton = document.createElement("BUTTON");
        newNavButton.id = `btnHoja ${i}`;
        newNavButton.classList.add("w3-bar-item");
        newNavButton.classList.add("w3-button");
        if (i == 0) {newNavButton.classList.add("w3-white");}
        newNavButton.innerHTML = nameSheet;
        newNavButton.setAttribute("onclick", `openTab('Hoja ${i}')`);
        navigation.appendChild(newNavButton);

        if (i == sheetsXML.length - 1) { 
            //metemos un boton de logout para cerrar la sesion actual
            const logout = document.createElement("DIV");
            navigation.appendChild(logout);
            logout.classList.add("w3-bar-item");
            logout.classList.add("w3-button");
            logout.classList.add("noSelection");
            logout.style.float = "right";
            logout.innerHTML = "✖"; //Heavy Multiplication X... No hay mejor símbolo para desconectar la aplicación
            logout.title = traductor.GetText('message-logout');
            logout.onclick = function () {location.reload();} //recarga la página, lo que lleva a la pantalla de login

            //metemos la hora en la esquina superior derecha
            const hour = document.createElement("DIV");
            navigation.appendChild(hour);
            hour.classList.add("w3-bar-item");
            hour.classList.add("noSelection");
            hour.style.float = "right";

            //y visualizamos el estado de la conexión: CONECTADO / DESCONECTADO
            const connectionStatus = document.createElement("DIV");
            navigation.appendChild(connectionStatus);
            connectionStatus.id = "connectionStatus";
            connectionStatus.classList.add("w3-bar-item");
            connectionStatus.classList.add("w3-hover-green");
            connectionStatus.classList.add("noSelection");
            connectionStatus.style.float = "right";
            connectionStatus.style.position = "relative";
            connectionStatus.title = traductor.GetText('message-connected-since') + getDateString();

            let desconectado = false;

            //const t = 
            setInterval(function() { 
                //actualiza hora
                hour.innerHTML = getDateString();
                //revisa estado de la conexión
                if (connected == true) {
                    desconectado = false;
                    connectionStatus.classList.add("w3-text-green");
                    connectionStatus.innerHTML = traductor.GetText('message-connected');
                } else if (desconectado == false){
                    desconectado = true; //solo se ejecuta una vez
                    connectionStatus.classList.remove("w3-text-green");
                    connectionStatus.classList.add("w3-red");
                    connectionStatus.classList.add("w3-hover-grey");
                    connectionStatus.title += "\n" + traductor.GetText('message-disconnected-since') + getDateString();
                    connectionStatus.innerHTML = traductor.GetText('message-disconnected');
                    alert(traductor.GetText('message-disconnected'));
                    //clearInterval(t); //ya no actualiza más la hora
                }
            }, 100);
        }
        
		const graphsXML = sheetsXML[i].getElementsByTagName("Graph");
        appendElements(graphsXML, elementSheet);
        const graphsXYXML = sheetsXML[i].getElementsByTagName("GraphXY");
        appendElements(graphsXYXML, elementSheet);
        const tablesXML = sheetsXML[i].getElementsByTagName("Table");
        appendElements(tablesXML, elementSheet, "table"); //los elementos tabla se tratan un poco especial
        const tablesXYXML = sheetsXML[i].getElementsByTagName("TableXY");
        appendElements(tablesXYXML, elementSheet, "table"); //los elementos tabla se tratan un poco especial
        const schemasXML = sheetsXML[i].getElementsByTagName("Schema");
        appendElements(schemasXML, elementSheet, "schema");
        const logsXML = sheetsXML[i].getElementsByTagName("Log");
        appendElements(logsXML, elementSheet, "log"); //los elementos log se tratan especial, como las tablas

        i == 0 ? elementSheet.style.display="block" : elementSheet.style.display="none";

        remoteInterface.appendChild(elementSheet);

        const barraInferior = document.getElementById("barra-inferior");
        barraInferior.innerHTML = `
            <div class="w3-container w3-light-grey">
                <p>CIN Advanced Systems Group</p>
            </div>
        `;
    }
}

/**
 * Crea el elemento HTML de cada widget y lo adjunta a su Hoja (pestaña) correspondiente
 * @param {string} elementsXML 
 * @param {Element} elementSheet 
 * @param {string} type Se especifica si es schema, table o log
 */
function appendElements(elementsXML, elementSheet, type = "") {
    for(let j = 0; j < elementsXML.length; j++) {
        const name = elementsXML[j].getAttribute("name");
        const position = elementsXML[j].getAttribute("position");
        const size = elementsXML[j].getAttribute("size");

        const pos = eval(position);
        const posX = pos[0];
        const posY = pos[1];
        const tam = eval(size);
        let tamX;
        let tamY;
        if (type == "schema") {
            tamX = undefined;
            tamY = undefined;
            if (elementsXML[j].getAttribute("draw") == undefined) {
                tamX = eval(elementsXML[j].getAttribute("width"));
                tamY = eval(elementsXML[j].getAttribute("maxHeight"));
            }
        } else {
            tamX = tam[0];
            tamY = tam[1];
        }
        const widgetContainer = document.createElement("DIV");
        widgetContainer.style.position = "absolute";
        widgetContainer.style.top = `${posY}%`;
        widgetContainer.style.left = `${posX}%`;
        if (tamX != undefined && tamY != undefined) {
            widgetContainer.style.width = `${tamX}%`;
            widgetContainer.style.height = `${tamY}%`;
        }

        const elementWidget = document.createElement("DIV");
        elementWidget.classList.add("w3-card");
        elementWidget.id = name;
        elementWidget.style.width = "100%";
        if (type == "table") { 
            //si usamos plotly en table, lo de maxHeight no vale...
            elementWidget.style.maxHeight = "100%";
            const traspuesta = elementsXML[j].getAttribute("transpose").toLowerCase() == 'true';
            if (traspuesta) {
                //si la tabla es traspuesta hacemos opaco su contenedor
                widgetContainer.style.backgroundColor = "#eee";
            }
        } else if (type == "log") {
            elementWidget.style.maxHeight = "100%";
        } else {
            elementWidget.style.height = "100%";
        }
        widgetContainer.appendChild(elementWidget);
        elementSheet.appendChild(widgetContainer);
    }
}

/**
 * Devuelve la hora actual en el formato "2019-10-07 18:44:01"
 */
function getDateString() {
    const d = new Date();
    const year = d.getFullYear();
    let month = d.getMonth() + 1;
    if (month < 10) {month = '0' + month;}
    let day = d.getDate();
    if (day < 10) {day = '0' + day;}
    let hours = d.getHours();
    if (hours < 10) {hours = '0' + hours;}
    let minutes = d.getMinutes();
    if (minutes < 10) {minutes = '0' + minutes;}
    let seconds = d.getSeconds();
    if (seconds < 10) {seconds = '0' + seconds;}
    
    return `${year}-${month}-${day} ${hours}:${minutes}:${seconds}`;
}
