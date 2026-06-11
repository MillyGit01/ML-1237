/**
 * Descripción: RemoteInterface.js
 * Fecha Creación:25-12-2018		Creado por: Jorge Marina Juárez
 * Fecha Revision:					Revisado por:
 * Modificaciones:
 * Fecha Modificación: 14-06-2019         Modificado por: Miguel Queiruga Portela
 *
 * (c)2018 DSIplus & CIN group
 */

let websocket = null;	//Socket para la comunicación con la aplicación RemoteInterface servidor
let logAreas = [];		//Objeto donde escribir el log, deberá definirse durante la configuración de la interface.
let connected = false;
//var logged = false;

//const cabeceraxml = "<?xml version=\"1.0\" encoding=\"UTF-8\"?>"
const commandmsg = "<DSIremoteInterface command='%1'>%2</DSIremoteInterface>";


function InitRemoteInterface() {
	const divscreen = document.getElementById("RemoteInterface"); //Área donde se pinta todo.
	InitWebSocket(); //Creamos el socket
	CreateRemoteInterfaceLogin(divscreen);
}

function InitWebSocket()
{
	try {
		if (websocket && websocket.readyState == 1)
			websocket.close();
		const wsProtocol = window.location.protocol == "https:" ? "wss:" : "ws:";
		const wsUri = wsProtocol+"//"+self.location.hostname+":"+webSocketPort;
		websocket = new WebSocket( wsUri );
		websocket.onopen = function () {
			DebugLog("CONNECTED");
			connected = true;
		};
		websocket.onclose = function () {
			DebugLog("DISCONNECTED");
			connected = false;
			const disconnected = document.getElementById("isDisconnected");
			const loginSubmit = document.getElementById("loginSubmit");
			if (disconnected != null) {
				disconnected.style.display = "block";
				loginSubmit.disabled = "true";
			}
		};
		websocket.onmessage = function (evt) {
//*
// Remember when we started
const start = new Date().getTime();
//*/

			ProcessMsg(evt.data);
			//console.log(evt.data);  // Útil para ver lo que llega del servidor (en bruto)

//*
// Remember when we finished
const end = new Date().getTime();
// Now calculate and output the difference
//console.log("tiempo total en procesar mensaje: " + (end - start));
//*/

		};
		websocket.onerror = function (evt) {
			DebugLog('ERROR: ' + evt.data);
		};
	} catch (exception) {
		DebugLog('ERROR: ' + exception);
	}
}

function DebugLog(message)
{
	if (logAreas.length > 0) {
		for(let k = 0; k < logAreas.length; k++) {
			logAreas[k].value += message + "\n";
			logAreas[k].scrollTop = logAreas[k].scrollHeight;
		}
	} else {
		console.log(message);
	}
}

let htmlDefined = false;
function ProcessMsg(msg)
{
	const xmlDoc = new DOMParser().parseFromString(msg, 'text/xml');
	const raiz = xmlDoc.getElementsByTagName('DSIremoteInterface');
	const datetime = raiz[0].getAttribute("datetime"); //saco de aquí el datetime del mensaje para utilizarlo en los log y en los csv
	if (raiz.length != 1)
		DebugLog(traductor.GetText("message-server-invalid") + ": " + msg);
	let mensaje_valido = false;
	//Determinamos qué contiene el mensaje:
	if (xmlDoc.getElementsByTagName('SignalUpdate').length == 1) {
		//const signalsXML = xmlDoc.getElementsByTagName('SignalUpdate')[0].getElementsByTagName("Signal")[0];
		const signalsXML = xmlDoc.getElementsByTagName('SignalUpdate')[0].getElementsByTagName("Signal");
		ProcessSignalUpdate(signalsXML);
		DebugLog("Mensaje de actualización de señal");
		mensaje_valido = true;
	} else if (xmlDoc.getElementsByTagName('SignalConfiguration').length == 1) {
		const signalConfigurationXML = xmlDoc.getElementsByTagName('SignalConfiguration')[0];
		ProcessSignalConfiguration(signalConfigurationXML);
		DebugLog("Mensaje de configuración de señales");
		mensaje_valido = true;
	}	else if (xmlDoc.getElementsByTagName('InteractiveTableConfiguration').length == 1) {
			const interactiveTableConfigurationXML = xmlDoc.getElementsByTagName('InteractiveTableConfiguration')[0];
			ProcessInteractiveTableConfiguration(interactiveTableConfigurationXML);
			DebugLog("Mensaje de configuración de tablas interactivas");
			mensaje_valido = true;
	} else if (xmlDoc.getElementsByTagName('Configuration').length == 1) {
		const configurationXML = xmlDoc.getElementsByTagName('Configuration')[0];
		htmlDefined = ProcessConfiguration(configurationXML);
		DebugLog("Mensaje de configuración");

		modalError = new ModalLogError();
		modalWarning = new ModalLogWarning();
		modalStatus = new ModalLogStatus();
		//y enlazamos con los elementos graficos indicados por el .ric
		enlazarGraficas(xmlDoc);
		enlazarGraficasXY(xmlDoc);
		enlazarTablas(xmlDoc);
		enlazarTablasXY(xmlDoc);
		enlazarSchemas(xmlDoc);
		enlazarLogs(xmlDoc);
		SendRemoteInterfaceSignalRequest();  // Solicita al servidor que le envíe las señales en el buffer
		mensaje_valido = true;
		
	} else if (xmlDoc.getElementsByTagName('Data').length == 1) {
		const dataXML = xmlDoc.getElementsByTagName('Data')[0];
		ProcessData(datetime, dataXML);
		DebugLog("Mensaje de datos");
		mensaje_valido = true;
	} else if (xmlDoc.getElementsByTagName('Defects').length == 1) {
		const defectsXML = xmlDoc.getElementsByTagName('Defects')[0];
		ProcessDefects(datetime, defectsXML);
		DebugLog("Mensaje de defectos");
		mensaje_valido = true;
	} else if (xmlDoc.getElementsByTagName('Widgets').length == 1) {
		const widgetsXML = xmlDoc.getElementsByTagName('Widgets')[0];
		widgets = ProcessWidgets(widgetsXML);
		DebugLog("Mensaje de widgets");
		mensaje_valido = true;
	} else if (xmlDoc.getElementsByTagName('WidgetUpdate').length == 1) {
		const widgets = xmlDoc.getElementsByTagName('WidgetUpdate')[0].getElementsByTagName("Widget");
		ProcessWidgetUpdate(widgets);
		DebugLog("Mensaje de activación/desactivación de widgets");
		mensaje_valido = true;
	} else if (xmlDoc.getElementsByTagName('NameUpdate').length == 1) {
		const nameXML = xmlDoc.getElementsByTagName('NameUpdate')[0].getElementsByTagName("Name");
		ProcessNameUpdate(nameXML);
		DebugLog("Mensaje de cambio de nombre de contenedor");
		mensaje_valido = true;
	} else if (xmlDoc.getElementsByTagName('ClearContainer').length == 1) {
		const containerXML = xmlDoc.getElementsByTagName('ClearContainer')[0].getElementsByTagName("Container");
		ProcessClearContainer(containerXML);
		DebugLog("Mensaje de limpieza de contenedor");
		mensaje_valido = true;
	} else if (xmlDoc.getElementsByTagName('ClearSchemaImages').length == 1) {
		const schemaXML = xmlDoc.getElementsByTagName('ClearSchemaImages')[0].getElementsByTagName("Schema");
		ProcessClearSchemaImages(schemaXML);
		DebugLog("Mensaje de limpieza de imágenes de Schema");
		mensaje_valido = true;
	} else if (xmlDoc.getElementsByTagName('DisplaySchemaImage').length == 1) {
		const imageXML = xmlDoc.getElementsByTagName('DisplaySchemaImage')[0].getElementsByTagName("Image");
		ProcessDisplaySchemaImage(imageXML);
		DebugLog("Mensaje de visibilización de imagen en Schema");
		mensaje_valido = true;
	} else if (xmlDoc.getElementsByTagName('SelectTableRow').length == 1) {
		const tableRowXML = xmlDoc.getElementsByTagName('SelectTableRow')[0].getElementsByTagName("TableRow");
		ProcessSelectTableRow(tableRowXML);
		DebugLog("Mensaje de selección de fila en Table");
		mensaje_valido = true;
	} else if (xmlDoc.getElementsByTagName('DisplayAlert').length == 1) {
		const alertXML = xmlDoc.getElementsByTagName('DisplayAlert')[0].getElementsByTagName("Alert");
		ProcessDisplayAlert(alertXML);
		DebugLog("Mensaje de alerta");
		mensaje_valido = true;
	} else if (xmlDoc.getElementsByTagName('SetCheckBox').length == 1) {
		const checkBoxXML = xmlDoc.getElementsByTagName('SetCheckBox')[0].getElementsByTagName("CheckBox");
		ProcessSetCheckBox(checkBoxXML);
		DebugLog("Mensaje de SetCheckBox");
		mensaje_valido = true;
	} else if (xmlDoc.getElementsByTagName('SetInput').length == 1) {
		const inputXML = xmlDoc.getElementsByTagName('SetInput')[0].getElementsByTagName("Input");
		ProcessSetInput(inputXML);
		DebugLog("Mensaje de SetInput");
		mensaje_valido = true;
	} else if (xmlDoc.getElementsByTagName('ChangeSchemaImageSrc').length == 1) {
		const schemaXML = xmlDoc.getElementsByTagName('ChangeSchemaImageSrc')[0].getElementsByTagName("Schema");
		ProcessChangeSchemaImageSrc(schemaXML);
		DebugLog("Mensaje de ChangeSchemaImageSrc");
		mensaje_valido = true;
	} else if (xmlDoc.getElementsByTagName('DrawSchemaImage').length == 1) {
		const schemaXML = xmlDoc.getElementsByTagName('DrawSchemaImage')[0].getElementsByTagName("Schema");
		ProcessDrawSchemaImage(schemaXML);
		DebugLog("Mensaje de DrawSchemaImage");
		mensaje_valido = true;
	} else if (xmlDoc.getElementsByTagName('ChangeSchemaDataPosSize').length == 1) {
		const dataXML = xmlDoc.getElementsByTagName('ChangeSchemaDataPosSize')[0].getElementsByTagName("Data");
		ProcessChangeSchemaDataPosSize(dataXML);
		DebugLog("Mensaje de ChangeSchemaDataPosSize");
		mensaje_valido = true;
	} else if (xmlDoc.getElementsByTagName('ChangeSchemaTextDataPosSize').length == 1) {
		const textDataXML = xmlDoc.getElementsByTagName('ChangeSchemaTextDataPosSize')[0].getElementsByTagName("TextData");
		ProcessChangeSchemaTextDataPosSize(textDataXML);
		DebugLog("Mensaje de ChangeSchemaTextDataPosSize");
		mensaje_valido = true;
	} else if (xmlDoc.getElementsByTagName('SchemaBorderBlink').length == 1) {
		const blinkXML = xmlDoc.getElementsByTagName('SchemaBorderBlink')[0].getElementsByTagName("Schema");
		ProcessSchemaBorderBlink(blinkXML);
		DebugLog("Mensaje de SchemaBorderBlink");
		mensaje_valido = true;
	} else if (xmlDoc.getElementsByTagName('SchemaBorder').length == 1) {
		const borderXML = xmlDoc.getElementsByTagName('SchemaBorder')[0].getElementsByTagName("Schema");
		ProcessSchemaBorder(borderXML);
		DebugLog("Mensaje de SchemaBorder");
		mensaje_valido = true;
	} else if (xmlDoc.getElementsByTagName('SaveFile').length == 1) {
		const fileNameXML = xmlDoc.getElementsByTagName('SaveFile')[0].getElementsByTagName("FileName");
		const fileContentsXML = xmlDoc.getElementsByTagName('SaveFile')[0].getElementsByTagName("FileContents");
		ProcessSaveFile(fileNameXML, fileContentsXML);
		DebugLog("Mensaje de SaveFile");
		mensaje_valido = true;
	} else if (xmlDoc.getElementsByTagName('GetSchemaClick').length == 1) {
		const schemaXML = xmlDoc.getElementsByTagName('GetSchemaClick')[0].getElementsByTagName("Schema");
		ProcessGetSchemaClick(schemaXML);
		DebugLog("Mensaje de GetSchemaClick");
		mensaje_valido = true;
	} else if (xmlDoc.getElementsByTagName('SelectDefectSchema').length == 1) {
		const schemaXML = xmlDoc.getElementsByTagName('SelectDefectSchema')[0].getElementsByTagName("Schema");
		ProcessSelectDefectSchema(schemaXML);
		DebugLog("Mensaje de SelectDefectSchema");
		mensaje_valido = true;
	}
	if(xmlDoc.getElementsByTagName('Info').length == 1)	//El info podría venir con cualquiera de los otros 2 mensajes.
	{
		DebugLog("Mensaje de información");
		mensaje_valido = true;
		//console.info(xmlDoc.getElementsByTagName('Info')[0]);
		//si es info acerca del login se lo pasamos a una funcion de RemoteInterfaceLoggin
		loginInfo(xmlDoc.getElementsByTagName('Info')[0]);
	}
	if(!mensaje_valido)	{
		DebugLog(traductor.GetText("message-server-unknown")+": "+msg);
	}
}

///////////cosas de miguel, para enlazar los elementos graficos de XML con el html actualmente existente/////////////////
const objetosSeñal = []; //almacenamos aqui la configuracion de las señales desde el servidor
const objetosInteractiveTable = []; //almacenamos aquí la configuración de las tablas interactivas desde el servidor
const objetosGrafica = []; //aqui voy a meter todos los objetos de grafica que genere... tengo que buscar un sitio mejor para esta variable...
const objetosGraficaXY = [];
const objetosTabla = [];
const objetosTablaXY = [];
const objetosSchema = [];
const objetosLog = [];
let widgets = {}; //aqui se almacenan los widgets que el servidor permite
let modalError;
let modalWarning;
let modalStatus;

/**
 * Adecúa una string de color para que pueda definir correctamente un color.
 * 0xABCDEF -> #ABCDEF -> rgb(r,g,b) -> rgba(r,g,b,a)
 * @param {string} color  
 * @returns String de color adecuada
 */
function ParseColor(color) 
{
	let c1 = 0;
	let c2 = 0;
	let c3 = 0;
	let c4 = 1;
	let rgbaColor = "rgba(255,255,255,1)";
	if (color == null || color == undefined || color == "" || color == "null" || color == "none") {
		return color;
	}
	color = color.toLowerCase();
	// Si nos toca un 0x
	if (color.substring(0,2) == "0x") {
		color = "#" + color.substring(2, color.length);
	}
	// Si nos toca un #
	if (color.substring(0,1) == "#") {
		if (color.length == 4) { // #fff
			c1 = parseInt(color.substring(1,2), 16) * 17;
			c2 = parseInt(color.substring(2,3), 16) * 17;
			c3 = parseInt(color.substring(3,4), 16) * 17;
		} else if (color.length == 7) { // #ffffff
			c1 = parseInt(color.substring(1,3), 16);
			c2 = parseInt(color.substring(3,5), 16);
			c3 = parseInt(color.substring(5,7), 16);
		} else if (color.length == 9) { // #ffffffaa
			c1 = parseInt(color.substring(1,3), 16);
			c2 = parseInt(color.substring(3,5), 16);
			c3 = parseInt(color.substring(5,7), 16);
			c4 = parseInt(color.substring(7,9), 16) / 255;
		}
	}
	// Si nos toca un rgb
  	if (color.substring(0,4) == "rgb(") {
		const rgbSplitted = color.split(",");
		// Quitamos cualquier caracter que no sea un dígito
		c1 = rgbSplitted[0].replace(/\D/g, "");
		c2 = rgbSplitted[1].replace(/\D/g, "");
		c3 = rgbSplitted[2].replace(/\D/g, "");
	}
	// Si nos toca un rgba
	if (color.substring(0,4) == "rgba") {
		return color;
	}
	rgbaColor = `rgba(${c1}, ${c2}, ${c3}, ${c4})`;
	return rgbaColor;
}

/**
 * Determina el color de texto que mejor contrasta con un fondo.
 * Por ahora no realiza ningún cálculo. Se deja por defecto el color de texto en negro.
 * @param {string} rgbaString Color de fondo especificado, en rgba
 * @return {string} Color de texto que mejor contrasta con el color de fondo especificado 
 */
function getTextColor(rgbaString) 
{
	//https://stackoverflow.com/questions/3942878/how-to-decide-font-color-in-white-or-black-depending-on-background-color
	if (rgbaString == null || rgbaString == undefined || rgbaString == "" || rgbaString == "null" || rgbaString == "none") { return "black";}
	const rgbSplitted = rgbaString.split(",");
	//quitamos cualquier caracter que no sea un digito
	const R = rgbSplitted[0].replace(/\D/g, "");
	const G = rgbSplitted[1].replace(/\D/g, "");
	const B = rgbSplitted[2].replace(/\D/g, "");
	if (R == 244 && G == 67 && B == 54) {  // Si coincide con el verde de w3.css
		return "white";
	}
	let r = R / 255;
	if (r <= 0.03928) { r = r/12.92; } else { r = Math.pow(((r+0.055)/1.055), 2.4); }
	let g = G / 255;
	if (g <= 0.03928) { g = g/12.92; } else { g = Math.pow(((g+0.055)/1.055), 2.4); }
	let b = B / 255;
	if (b <= 0.03928) { b = b/12.92; } else { b = Math.pow(((b+0.055)/1.055), 2.4); }

	const L = 0.2126 * r + 0.7152 * g + 0.0722 * b;
	if (L > 0.179) {
		return "black";
	} else {
		return "white";
	}
}


