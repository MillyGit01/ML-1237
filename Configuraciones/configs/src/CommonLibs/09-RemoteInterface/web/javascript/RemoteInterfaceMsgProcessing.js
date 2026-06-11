/**
 * Procesa un cambio en las tolerancias o valor nominal de las señales especificadas
 * @param {string} signalsXML 
 */
function ProcessSignalUpdate(signalsXML)
{
    for (let i = 0; i < signalsXML.length; i++) {
        const signalXML = signalsXML[i];

        const id = signalXML.getAttribute("id");
        const range = eval(signalXML.getAttribute("range")); //quizas es demasiado poner aqui un eval
        const nominal = eval(signalXML.getAttribute("nominal"));
            
        for (let j = 0; j < objetosSeñal.length; j++) {
            if (objetosSeñal[j].id == id) {
                objetosSeñal[j].range = range;
                objetosSeñal[j].nominal = nominal;
            }
        }
        //actualizamos los rangos, pensado para cuando se actualiza la configuracion de las señales
        //actualiza rango de las columnas...
        for (let j = 0; j < objetosTabla.length; j++) {
            const cabecera = objetosTabla[j].transpose == false ? objetosTabla[j].tablaCabecera.firstChild.firstChild : objetosTabla[j].dobleContenedor.firstChild.firstChild;
            for (let k = 1; k < objetosTabla[j].columnasObj.length; k++) {
                const columna = objetosTabla[j].columnasObj[k];
                if (id == columna.id) {
                    columna.toleranciaMin = range[0];
                    columna.toleranciaMax = range[1];
                    columna.nominalValue = nominal;
                }
        
                //actualizamos hover para ver nuevos rangos de tolerancia en la cabecera
                //hover sobre celda y da informacion sobre valor nominal, tolerancia inferior y superior
                //si no se dispone del valor nominal, no se muestra
                if (columna.nominalValue != undefined) {
                    cabecera.childNodes[k].title = 
    `${columna.name}:
    ${traductor.GetText('message-data-title-tol-min')}: ${columna.toleranciaMin} ${columna.units}
    ${traductor.GetText('message-data-title-nominal')}: ${columna.nominalValue} ${columna.units}
    ${traductor.GetText('message-data-title-tol-max')}: ${columna.toleranciaMax} ${columna.units}
    `;
                } else {
                    cabecera.childNodes[k].title = 
    `${columna.name}:
    ${traductor.GetText('message-data-title-tol-min')}: ${columna.toleranciaMin} ${columna.units}
    ${traductor.GetText('message-data-title-tol-max')} ${columna.toleranciaMax} ${columna.units}
    `;
                }
            }
        }
        //actualiza tablas XY...
        for (let j = 0; j < objetosTablaXY.length; j++) {
            const cabecera = objetosTablaXY[j].transpose == false ? objetosTablaXY[j].tablaCabecera.firstChild.firstChild : objetosTablaXY[j].dobleContenedor.firstChild.firstChild;
            if (id == objetosTablaXY[j].idSignal && range.length > 2) {
                objetosTablaXY[j].columnasObj[0].toleranciaMin = range[0];
                objetosTablaXY[j].columnasObj[0].toleranciaMax = range[1];
                objetosTablaXY[j].columnasObj[1].toleranciaMin = range[2];
                objetosTablaXY[j].columnasObj[1].toleranciaMax = range[3];
                if (range.length > 4) {
                    objetosTablaXY[j].columnasObj[2].toleranciaMin = range[4];
                    objetosTablaXY[j].columnasObj[2].toleranciaMax = range[5];
                }
        
                //actualizar title de cabecera (exceptuando el angulo)
                for (let k = 0; k < objetosTablaXY[j].columnasObj.length - 1; k++) {
                    const columna = objetosTablaXY[j].columnasObj[k];
                    if (columna.nominalValue != undefined) {
                        cabecera.childNodes[k].title = 
    `${columna.name}:
    ${traductor.GetText('message-data-title-tol-min')}: ${columna.toleranciaMin} ${columna.units}
    ${traductor.GetText('message-data-title-nominal')}: ${columna.nominalValue} ${columna.units}
    ${traductor.GetText('message-data-title-tol-max')}: ${columna.toleranciaMax} ${columna.units}
    `;
                    } else {
                        cabecera.childNodes[k].title = 
    `${columna.name}:
    ${traductor.GetText('message-data-title-tol-min')}: ${columna.toleranciaMin} ${columna.units}
    ${traductor.GetText('message-data-title-tol-max')}: ${columna.toleranciaMax} ${columna.units}
    `;
                    }
                }
            }
        }
        //actualiza rango de los datas...
        for (let j = 0; j < objetosSchema.length; j++) {
            for (let k = 0; k < objetosSchema[j].objetosData.length; k++) {
                const data = objetosSchema[j].objetosData[k];
                if (id == data.id) {
                    data.toleranciaMin = range[0];
                    data.toleranciaMax = range[1];
                    data.nominalValue = nominal;
                    if (nominal == undefined && (nominal < range[0] || nominal > range[1]) ) {
                        //entendemos que el usuario se olvida del valor nominal
                        data.nominalValue = (range[0] + range[1]) / 2;
                    }
                    data.elementoData.title = 
    `${data.name}:
    ${traductor.GetText('message-data-title-tol-min')}: ${data.toleranciaMin +  " " + data.units}
    ${traductor.GetText('message-data-title-nominal')}: ${data.nominalValue + " " + data.units}
    ${traductor.GetText('message-data-title-tol-max')}: ${data.toleranciaMax +  " " + data.units}`;
                    break;
                }
            }
        }
    } 
}

/**
 * Procesa un mensaje de datos de medidas
 * @param {string} datetime Fecha y hora en la que el servidor envió el mensaje, aparece en el XML del mensaje.
 * @param {string} dataXML 
 */
function ProcessData(datetime, dataXML)
{		
	let graficasAPintar = [];
	let tablasAPintar = [];

	const bloquesXML = dataXML.getElementsByTagName('Block');

	for (let i = 0; i < bloquesXML.length; i++) {
		const bloqueMensaje = new Bloque();
		const bloqueXML = bloquesXML[i];
		const señalesXML = bloqueXML.getElementsByTagName('Signal');

		for (let j = señalesXML.length-1; j >= 0; j--) {
			const señalXML = señalesXML[j];
			const idSeñal = señalXML.getAttribute("id");
			let tipoSeñal = undefined;
			//buscamos la señal y vemos de que tipo es...
			for (let k = 0; k < objetosSeñal.length; k++) {
				if (idSeñal == objetosSeñal[k].id) {
					tipoSeñal = objetosSeñal[k].type;
				}
			}
			
            if (tipoSeñal == 0) {//si nos encontramos con una Señal X, independiente
				const señalIndependiente = new Señal(idSeñal);
				//tenemos la variable independiente, recogemos los datos
				const valoresXML = señalXML.getElementsByTagName('v');
				for (let z = 0; z < valoresXML.length; z++) {
                    if (valoresXML[z].childNodes[0] == undefined) {
                        señalIndependiente.nuevoValor("-");
                    } else {
                        señalIndependiente.nuevoValor(valoresXML[z].childNodes[0].nodeValue);
                    }
				}
				bloqueMensaje.nuevaSeñalIndependiente(señalIndependiente);
				continue;
			} else if (tipoSeñal == 1 ||tipoSeñal == undefined) { //si es Señal Y (si es undefined puede ser un log)
				const señalDependiente = new Señal(idSeñal);
				const valoresXML = señalXML.getElementsByTagName('v');
				for (let z = 0; z < valoresXML.length; z++) {
                    if (valoresXML[z].childNodes[0] == undefined) {
                        señalDependiente.nuevoValor("-");
                    } else {
                        señalDependiente.nuevoValor(valoresXML[z].childNodes[0].nodeValue);
                    }
				}
				bloqueMensaje.nuevaSeñalDependiente(señalDependiente);
			} else if (tipoSeñal == 2) { //si es Señal XY
				const señalXY = new Señal(idSeñal);
				const valoresXXML = señalXML.getElementsByTagName("x");
				const valoresYXML = señalXML.getElementsByTagName("y");
				for (let z = 0; z < valoresXXML.length; z++) {
                    if (valoresXXML[z].childNodes[0] == undefined && valoresYXML[z].childNodes[0] == undefined) {
                        señalXY.nuevoValorXY("-");
                    } else {
                        señalXY.nuevoValorXY(valoresXXML[z].childNodes[0].nodeValue, valoresYXML[z].childNodes[0].nodeValue);
                    }
				}
				bloqueMensaje.nuevaSeñalXY(señalXY);
			}
		}

		const aPintar = bloqueMensaje.graficarBloque(datetime);
		graficasAPintar.push(...aPintar[0]);
		tablasAPintar.push(...aPintar[1]);
	}


	//pintamos lo que haya que pintar
	tablasAPintar = [...new Set(tablasAPintar)]; //me quedo solo con los items unicos
	for (let i = 0; i < tablasAPintar.length; i++) {
		tablasAPintar[i].dibujarTabla();
	}

	graficasAPintar = [...new Set(graficasAPintar)]; //me quedo solo con los items unicos
	for (let i = 0; i < graficasAPintar.length; i++) {
		graficasAPintar[i].dibujarLineas();
	}
}


/**
 * Procesa un mensaje de defectos
 * @param {string} datetime 
 * @param {string} defectsXML 
 */
function ProcessDefects(datetime, defectsXML) {
    const partsXML = defectsXML.getElementsByTagName('Part');
    for (let i = 0; i < partsXML.length; i++) {
        const partXML = partsXML[i];
        const partId = partXML.getAttribute("partId");
        const schemaId = partXML.getAttribute("schemaId");
        const part = new Part(partId, schemaId);
        part.asociarASchema();
        
        //y ahora vamos a ver los defectos que tiene el part y a dibujarlos...
        const defectsRectXML = defectsXML.getElementsByTagName('XYDefectRectangular');
        for (let j = 0; j < defectsRectXML.length; j++) {
            const defectRectXML = defectsRectXML[j];
            const x = defectRectXML.getAttribute("x");
            const y = defectRectXML.getAttribute("y");
            const deltaX = defectRectXML.getAttribute("deltaX");
            const deltaY = defectRectXML.getAttribute("deltaY");
            const color = defectRectXML.getAttribute("color");
            const defectId = defectRectXML.getAttribute("defect_id");
            const labelText = defectRectXML.getAttribute("label_text");
            const labelColor = defectRectXML.getAttribute("label_color");
            part.dibujarDefectoRectangular(x, y, deltaX, deltaY, color, defectId, labelText, labelColor);
        }

        const defectsCircXML = defectsXML.getElementsByTagName('XYDefectCircular');
        for (let j = 0; j < defectsCircXML.length; j++) {
            const defectCircXML = defectsCircXML[j];
            const x = defectCircXML.getAttribute("x");
            const y = defectCircXML.getAttribute("y");
            const diameterX = defectCircXML.getAttribute("diameterX");
            const diameterY = defectCircXML.getAttribute("diameterY");
            const color = defectCircXML.getAttribute("color");
            const defectId = defectCircXML.getAttribute("defect_id");
            const labelText = defectCircXML.getAttribute("label_text");
            const labelColor = defectCircXML.getAttribute("label_color");
            part.dibujarDefectoCircular(x, y, diameterX, diameterY, color, defectId, labelText, labelColor);
        }
    }
}



/**
 * Procesa y guarda los widgets permitidos por el servidor
 * @param {string} widgetsXML 
 * @returns Objeto en el que se guardan los tipos e ids de los widgets permitidos
 */
function ProcessWidgets(widgetsXML)
{
    const widgetsPermitidos = {};

    //Input
    const inputsXML = widgetsXML.getElementsByTagName('Input');
    const inputsArray = [];
    for (let i = 0; i < inputsXML.length; i++) {
        const nuevoInput = {};
        nuevoInput.id = inputsXML[i].getAttribute("id");
        nuevoInput.enabled = inputsXML[i].getAttribute("enabled");
        nuevoInput.onchangesend = inputsXML[i].getAttribute("onchangesend");
        nuevoInput.type = inputsXML[i].getAttribute("type");
        nuevoInput.command = inputsXML[i].getAttribute("command");
        inputsArray.push(nuevoInput);
    }
    widgetsPermitidos.inputs = inputsArray;

    //SpinBox
    const spinBoxsXML = widgetsXML.getElementsByTagName('SpinBox');
    const spinBoxsArray = [];
    for (let i = 0; i < spinBoxsXML.length; i++) {
        const nuevoSpinBox = {};
        nuevoSpinBox.id = spinBoxsXML[i].getAttribute("id");
        nuevoSpinBox.enabled = spinBoxsXML[i].getAttribute("enabled");
        nuevoSpinBox.onchangesend = spinBoxsXML[i].getAttribute("onchangesend");
        nuevoSpinBox.command = spinBoxsXML[i].getAttribute("command");
        nuevoSpinBox.range = spinBoxsXML[i].getAttribute("range");
        nuevoSpinBox.step = spinBoxsXML[i].getAttribute("step");
        nuevoSpinBox.initialValue = spinBoxsXML[i].getAttribute("initialValue");
        spinBoxsArray.push(nuevoSpinBox);
    }
    widgetsPermitidos.spinBoxs = spinBoxsArray;

    //Slider
    const slidersXML = widgetsXML.getElementsByTagName('Slider');
    const slidersArray = [];
    for (let i = 0; i < slidersXML.length; i++) {
        const nuevoSlider = {};
        nuevoSlider.id = slidersXML[i].getAttribute("id");
        nuevoSlider.enabled = slidersXML[i].getAttribute("enabled");
        nuevoSlider.onchangesend = slidersXML[i].getAttribute("onchangesend");
        nuevoSlider.onreleasesend = slidersXML[i].getAttribute("onreleasesend");
        nuevoSlider.command = slidersXML[i].getAttribute("command");
        nuevoSlider.range = slidersXML[i].getAttribute("range");
        nuevoSlider.step = slidersXML[i].getAttribute("step");
        nuevoSlider.initialValue = slidersXML[i].getAttribute("initialValue");
        slidersArray.push(nuevoSlider);
    }
    widgetsPermitidos.sliders = slidersArray;

    //CheckBox
    const checkBoxsXML = widgetsXML.getElementsByTagName('CheckBox');
    const checkBoxsArray = [];
    for (let i = 0; i < checkBoxsXML.length; i++) {
        const nuevoCheckBox = {};
        nuevoCheckBox.id = checkBoxsXML[i].getAttribute("id");
        nuevoCheckBox.enabled = checkBoxsXML[i].getAttribute("enabled");
        nuevoCheckBox.onchangesend = checkBoxsXML[i].getAttribute("onchangesend");
        nuevoCheckBox.command = checkBoxsXML[i].getAttribute("command");
        nuevoCheckBox.checked = checkBoxsXML[i].getAttribute("checked");
        checkBoxsArray.push(nuevoCheckBox);
    }
    widgetsPermitidos.checkBoxs = checkBoxsArray;

    //ComboBox
    const comboBoxsXML = widgetsXML.getElementsByTagName('ComboBox');
    const comboBoxsArray = [];
    for (let i = 0; i < comboBoxsXML.length; i++) {
        const nuevoComboBox = {};
        nuevoComboBox.id = comboBoxsXML[i].getAttribute("id");
        nuevoComboBox.enabled = comboBoxsXML[i].getAttribute("enabled");
        nuevoComboBox.onchangesend = comboBoxsXML[i].getAttribute("onchangesend");
        nuevoComboBox.command = comboBoxsXML[i].getAttribute("command");
        nuevoComboBox.valuesNames = comboBoxsXML[i].getAttribute("values_names");
        nuevoComboBox.values = comboBoxsXML[i].getAttribute("values");
        comboBoxsArray.push(nuevoComboBox);
    }
    widgetsPermitidos.comboBoxs = comboBoxsArray;

    //RadioButtons
    const radioButtonsXML = widgetsXML.getElementsByTagName('RadioButtons');
    const radioButtonsArray = [];
    for (let i = 0; i < radioButtonsXML.length; i++) {
        const nuevoRadioButtons = {};
        nuevoRadioButtons.id = radioButtonsXML[i].getAttribute("id");
        nuevoRadioButtons.enabled = radioButtonsXML[i].getAttribute("enabled");
        nuevoRadioButtons.onchangesend = radioButtonsXML[i].getAttribute("onchangesend");
        nuevoRadioButtons.command = radioButtonsXML[i].getAttribute("command");
        nuevoRadioButtons.valuesNames = radioButtonsXML[i].getAttribute("values_names");
        nuevoRadioButtons.values = radioButtonsXML[i].getAttribute("values");
        radioButtonsArray.push(nuevoRadioButtons);
    }
    widgetsPermitidos.radioButtons = radioButtonsArray;

    //Button
    const buttonsXML = widgetsXML.getElementsByTagName('Button');
    const buttonsArray = [];
    for (let i = 0; i < buttonsXML.length; i++) {
        const nuevoButton = {};
        nuevoButton.id = buttonsXML[i].getAttribute("id");
        nuevoButton.enabled = buttonsXML[i].getAttribute("enabled");
        nuevoButton.onclicksend = buttonsXML[i].getAttribute("onclicksend");
        nuevoButton.onreleasesend = buttonsXML[i].getAttribute("onreleasesend");
        nuevoButton.critic = buttonsXML[i].getAttribute("critic");
        buttonsArray.push(nuevoButton);
    }
    widgetsPermitidos.buttons = buttonsArray;

    //ButtonImg
    const buttonsImgXML = widgetsXML.getElementsByTagName('ButtonImg');
    const buttonsImgArray = [];
    for (let i = 0; i < buttonsImgXML.length; i++) {
        const nuevoButtonImg = {};
        nuevoButtonImg.id = buttonsImgXML[i].getAttribute("id");
        nuevoButtonImg.enabled = buttonsImgXML[i].getAttribute("enabled");
        nuevoButtonImg.onclicksend = buttonsImgXML[i].getAttribute("onclicksend");
        nuevoButtonImg.onreleasesend = buttonsImgXML[i].getAttribute("onreleasesend");
        nuevoButtonImg.img_released = buttonsImgXML[i].getAttribute("img_released");
        nuevoButtonImg.img_pressed = buttonsImgXML[i].getAttribute("img_pressed");
        nuevoButtonImg.img_disabled = buttonsImgXML[i].getAttribute("img_disabled");
        buttonsImgArray.push(nuevoButtonImg);
    }
    widgetsPermitidos.buttonImgs = buttonsImgArray;

    //Joystick
    const joysticksXML = widgetsXML.getElementsByTagName('Joystick');
    const joysticksArray = [];
    for (let i = 0; i < joysticksXML.length; i++) {
        const nuevoJoystick = {};
        nuevoJoystick.id = joysticksXML[i].getAttribute("id");
        nuevoJoystick.enabled = joysticksXML[i].getAttribute("enabled");
        nuevoJoystick.square = joysticksXML[i].getAttribute("square");
        nuevoJoystick.commandX = joysticksXML[i].getAttribute("commandX");
        nuevoJoystick.commandY = joysticksXML[i].getAttribute("commandY");
        joysticksArray.push(nuevoJoystick);
    }
    widgetsPermitidos.joysticks = joysticksArray;

    return widgetsPermitidos;
}

/**
 * Procesa un mensaje de activación/desactivación de widgets...
 * @param {string} widgetUpdateXML 
 */
function ProcessWidgetUpdate(widgetUpdateXML)
{
    for (let i = 0; i < widgetUpdateXML.length; i++) {
        const widgetXML = widgetUpdateXML[i];

        const id = widgetXML.getAttribute("id");
        const widgetType = widgetXML.getAttribute("widget_type");
        let enabled = undefined;
        if (widgetXML.getAttribute("enabled")) {
            enabled = widgetXML.getAttribute("enabled").toLowerCase() == "true";
        }

        const valuesNames = widgetXML.getAttribute("values_names");
        const values = widgetXML.getAttribute("values");
        const index = widgetXML.getAttribute("index");

        for (let j = 0; j < objetosSchema.length; j++) {
            if (widgetType == "Button") {
                for (let k = 0; k < objetosSchema[j].objetosButton.length; k++) {
                    if (id == objetosSchema[j].objetosButton[k].id) {
                        objetosSchema[j].objetosButton[k].updateEnabled(enabled);
                    }
                }
            } else if (widgetType == "ButtonImg") {
                for (let k = 0; k < objetosSchema[j].objetosButtonImg.length; k++) {
                    if (id == objetosSchema[j].objetosButtonImg[k].id) {
                        objetosSchema[j].objetosButtonImg[k].updateEnabled(enabled);
                    }
                }
            } else if (widgetType == "ComboBox") {
                for (let k = 0; k < objetosSchema[j].objetosComboBox.length; k++) {
                    if (id == objetosSchema[j].objetosComboBox[k].id) {
                        objetosSchema[j].objetosComboBox[k].updateEnabled(enabled);
                        objetosSchema[j].objetosComboBox[k].updateItems(valuesNames, values);
                        objetosSchema[j].objetosComboBox[k].selectIndex(index);
                    }
                }
            } else if (widgetType == "Input") {
                for (let k = 0; k < objetosSchema[j].objetosInput.length; k++) {
                    if (id == objetosSchema[j].objetosInput[k].id) {
                        objetosSchema[j].objetosInput[k].updateEnabled(enabled);
                    }
                }
            } else if (widgetType == "SpinBox") {
                for (let k = 0; k < objetosSchema[j].objetosSpinBox.length; k++) {
                    if (id == objetosSchema[j].objetosSpinBox[k].id) {
                        objetosSchema[j].objetosSpinBox[k].updateEnabled(enabled);
                    }
                }
            } else if (widgetType == "Slider") {
                for (let k = 0; k < objetosSchema[j].objetosSlider.length; k++) {
                    if (id == objetosSchema[j].objetosSlider[k].id) {
                        objetosSchema[j].objetosSlider[k].updateEnabled(enabled);
                    }
                }
            } else if (widgetType == "CheckBox") {
                for (let k = 0; k < objetosSchema[j].objetosCheckBox.length; k++) {
                    if (id == objetosSchema[j].objetosCheckBox[k].id) {
                        objetosSchema[j].objetosCheckBox[k].updateEnabled(enabled);
                    }
                }
            } else if (widgetType == "RadioButtons") {
                for (let k = 0; k < objetosSchema[j].objetosRadioButtons.length; k++) {
                    if (id == objetosSchema[j].objetosRadioButtons[k].id) {
                        objetosSchema[j].objetosRadioButtons[k].updateEnabled(enabled);
                    }
                }
            } else if (widgetType == "Joystick") {
                for (let k = 0; k < objetosSchema[j].objetosJoystick.length; k++) {
                    if (id == objetosSchema[j].objetosJoystick[k].id) {
                        objetosSchema[j].objetosJoystick[k].updateEnabled(enabled);
                    }
                }
            }
        }
    }
}

/**
 * Procesa la actualización del nombre de un contenedor
 * @param {string} nameXML 
 */
function ProcessNameUpdate(nameXML) 
{
    const id = nameXML[0].getAttribute("id");
    const newName = nameXML[0].getAttribute("newName");

    for (let i = 0; i < objetosLog.length; i++) {
        if (id == objetosLog[i].id) {
            objetosLog[i].updateName(newName);
            return;
        }
    }
    for (let i = 0; i < objetosSchema.length; i++) {
        if (id == objetosSchema[i].id) {
            objetosSchema[i].updateName(newName);
            return;
        }
    }
    for (let i = 0; i < objetosTabla.length; i++) {
        if (id == objetosTabla[i].id) {
            objetosTabla[i].updateName(newName);
            return;
        }
    }
    for (let i = 0; i < objetosTablaXY.length; i++) {
        if (id == objetosTablaXY[i].id) {
            objetosTablaXY[i].updateName(newName);
            return;
        }
    }
    for (let i = 0; i < objetosGrafica.length; i++) {
        if (id == objetosGrafica[i].id) {
            objetosGrafica[i].updateName(newName);
            return;
        }
    }
    for (let i = 0; i < objetosGraficaXY.length; i++) {
        if (id == objetosGraficaXY[i].id) {
            objetosGraficaXY[i].updateName(newName);
            return;
        }
    }
}

/**
 * Procesa la limpieza de un contenedor
 * @param {string} containerXML 
 */
function ProcessClearContainer(containerXML) 
{
    const id = containerXML[0].getAttribute("id");
    // TODO, aun tengo que comprobar que funciona bien para todo tipo de contenedor

    for (let i = 0; i < objetosLog.length; i++) {
        if (id == objetosLog[i].id) {
            //objetosLog[i].clearContainer();
            return;
        }
    }
    for (let i = 0; i < objetosSchema.length; i++) {
        if (id == objetosSchema[i].id) {
            //objetosSchema[i].clearContainer();
            return;
        }
    }
    for (let i = 0; i < objetosTabla.length; i++) {
        if (id == objetosTabla[i].id) {
            objetosTabla[i].clearContainer();  // Probar en todas sus variantes...
            return;
        }
    }
    for (let i = 0; i < objetosTablaXY.length; i++) {
        if (id == objetosTablaXY[i].id) {
            //objetosTablaXY[i].clearContainer();
            return;
        }
    }
    for (let i = 0; i < objetosGrafica.length; i++) {
        if (id == objetosGrafica[i].id) {
            //objetosGrafica[i].clearContainer();
            return;
        }
    }
    for (let i = 0; i < objetosGraficaXY.length; i++) {
        if (id == objetosGraficaXY[i].id) {
            //objetosGraficaXY[i].clearContainer();
            return;
        }
    }
}

/**
 * Procesa la limpieza de imágenes de un Schema
 * @param {string} schemaXML 
 */
function ProcessClearSchemaImages(schemaXML) 
{
    const id = schemaXML[0].getAttribute("id");

    for (let i = 0; i < objetosSchema.length; i++) {
        if (id == objetosSchema[i].id) {
            objetosSchema[i].clearImages();
            return;
        }
    }
}

/**
 * Procesa la visualización de una imagen en un schema
 * @param {string} imageXML 
 */
function ProcessDisplaySchemaImage(imageXML) 
{
    const id = imageXML[0].getAttribute("idschema");
    const image = imageXML[0].getAttribute("idimage");

    for (let i = 0; i < objetosSchema.length; i++) {
        if (id == objetosSchema[i].id) {
            objetosSchema[i].displayImage(image);
            return;
        }
    }
}

/**
 * Procesa la selección de una fila en una tabla
 * @param {string} tableRowXML 
 */
function ProcessSelectTableRow(tableRowXML) 
{
    const idTable = tableRowXML[0].getAttribute("idtable");
    const row = tableRowXML[0].getAttribute("row");

    for (let i = 0; i < objetosTabla.length; i++) {
        if (idTable == objetosTabla[i].id) {
            objetosTabla[i].seleccionarFila(row);
            return;
        }
    }
}

/**
 * Visualiza una alerta...
 * @param {string} alertXML 
 */
function ProcessDisplayAlert(alertXML) 
{
    const message = alertXML[0].getAttribute("message");
    alert(message);
}

/**
 * Cambia el estado de los checkboxes indicados
 * @param {string} checkBoxXML 
 */
function ProcessSetCheckBox(checkBoxXML) 
{
    for (let i = 0; i < checkBoxXML.length; i++) {
        const checkBoxId = checkBoxXML[i].getAttribute("id");
        const checkBoxChecked = checkBoxXML[i].getAttribute("checked").toLowerCase() == "true";
        for (let j = 0; j < objetosSchema.length; j++) {
            for (let k = 0; k < objetosSchema[j].objetosCheckBox.length; k++) {
                const objetoCheckBox = objetosSchema[j].objetosCheckBox[k];
                if (objetoCheckBox.id == checkBoxId) {
                    objetoCheckBox.setChecked(checkBoxChecked);
                    break;
                }
            }
        }
    }
}

/**
 * Cambia el estado de los inputs indicados
 * @param {string} inputXML 
 */
function ProcessSetInput(inputXML) 
{
    for (let i = 0; i < inputXML.length; i++) {
        const inputId = inputXML[i].getAttribute("id");
        const inputContent = inputXML[i].getAttribute("content");
        for (let j = 0; j < objetosSchema.length; j++) {
            for (let k = 0; k < objetosSchema[j].objetosInput.length; k++) {
                const objetoInput = objetosSchema[j].objetosInput[k];
                if (objetoInput.id == inputId) {
                    objetoInput.setContent(inputContent);
                    break;
                }
            }
        }
    }
}

/**
 * Cambia el atributo src de la imagen base del schema indicado
 * @param {string} schemaXML 
 */
function ProcessChangeSchemaImageSrc(schemaXML)
{
    for (let i = 0; i < schemaXML.length; ++i) {
        const schemaId = schemaXML[i].getAttribute("id");
        const src = schemaXML[i].getAttribute("src");
        for (let j = 0; j < objetosSchema.length; ++j) {
            const objetoSchema = objetosSchema[j];
            if (schemaId == objetoSchema.id) {
                objetoSchema.imagenFondo.src = src;
                break;
            }
        }
    }
}

/**
 * Resalta el defecto en el schema especificado
 * @param {string} schemaXML 
 */
 function ProcessSelectDefectSchema(schemaXML)
 {
    const schemaId = schemaXML[0].getAttribute("id");
    const defectId = schemaXML[0].getAttribute("defect_id");

    for (let i = 0; i < objetosSchema.length; i++) {
        if (objetosSchema[i].id == schemaId) {
            objetosSchema[i].selectDefect(defectId);
            break;
        }
    }
 }

/**
 * Mueve y redimensiona el Data especificado. Si el tamaño es [-1,-1] no se altera.
 * @param {string} dataXml 
 */
function ProcessChangeSchemaDataPosSize(dataXml)
{
    for (let i = 0; i < dataXml.length; ++i) {
        const dataId = dataXml[i].getAttribute("id");
        const pos = eval(dataXml.getAttribute("pos"));
        const size = eval(dataXml.getAttribute("size"));
        
        for (let j = 0; j < objetosSchema.length; ++j) {
            for (let k = 0; k < objetosSchema[j].objetosData.length; ++k) {
                if (dataId == objetosSchema[j].objetosData[k].id) {
                    objetosSchema[j].objetosData[k].elementoData.style.left = `${pos[0]}%`;
                    objetosSchema[j].objetosData[k].elementoData.style.top = `${pos[1]}%`;
                    if (size[0] > 0 && size[1] > 0) {
                        objetosSchema[j].objetosData[k].elementoData.style.width = `${size[0]}%`;
                        objetosSchema[j].objetosData[k].elementoData.style.height = `${size[1]}%`;
                    }
                    break;
                }
            }
        }
    }
}

/**
 * Mueve y redimensiona el Data especificado. Si el tamaño es [-1,-1] no se altera.
 * @param {string} textDataXml 
 */
function ProcessChangeSchemaTextDataPosSize(textDataXml)
{
    for (let i = 0; i < textDataXml.length; ++i) {
        const textDataId = textDataXml[i].getAttribute("id");
        const pos = eval(textDataXml.getAttribute("pos"));
        const size = eval(textDataXml.getAttribute("size"));
        
        for (let j = 0; j < objetosSchema.length; ++j) {
            for (let k = 0; k < objetosSchema[j].objetosTextData.length; ++k) {
                if (textDataId == objetosSchema[j].objetosTextData[k].id) {
                    objetosSchema[j].objetosTextData[k].elementoTextData.style.left = `${pos[0]}%`;
                    objetosSchema[j].objetosTextData[k].elementoTextData.style.top = `${pos[1]}%`;
                    if (size[0] > 0 && size[1] > 0) {
                        objetosSchema[j].objetosTextData[k].elementoTextData.style.width = `${size[0]}%`;
                        objetosSchema[j].objetosTextData[k].elementoTextData.style.height = `${size[1]}%`;
                    }
                    break;
                }
            }
        }
    }
}

/**
 * Dibuja la imagen codificada en base64 sobre el schema indicado
 * @param {string} schemaXML 
 */
function ProcessDrawSchemaImage(schemaXML)
{
    console.log("ProcessDrawSchemaImage");
    for (let i = 0; i < schemaXML.length; ++i) {
        const schemaId = schemaXML[i].getAttribute("id");
        const src = schemaXML[i].getAttribute("src");
        for (let j = 0; j < objetosSchema.length; ++j) {
            const objetoSchema = objetosSchema[j];
            if (schemaId == objetoSchema.id) {
                objetoSchema.drawImage(src);
                break;
            }
        }
    }
}

/**
 * Activa o desactiva el borde parpadeante de los schemas especificados
 * @param {string} blinkXML
 */
function ProcessSchemaBorderBlink(blinkXML)
{
    for (let i = 0; i < blinkXML.length; i++) {
        const schemaId = blinkXML[i].getAttribute("id");
        const borderActivation = blinkXML[i].getAttribute("activation").toLowerCase() == "true";

        for (let j = 0; j < objetosSchema.length; j++) {
            if (objetosSchema[j].id == schemaId) {
                if (borderActivation) {
                    objetosSchema[j].activateBorderBlink();
                } else {
                    objetosSchema[j].deactivateBorderBlink();
                }
            }
        }
    }
}

/**
 * Establece el color del borde de los schemas especificados
 * @param {string} borderXML
 */
 function ProcessSchemaBorder(borderXML)
 {
     for (let i = 0; i < borderXML.length; i++) {
         const schemaId = borderXML[i].getAttribute("id");
         const color = borderXML[i].getAttribute("color");
 
         for (let j = 0; j < objetosSchema.length; j++) {
             if (objetosSchema[j].id == schemaId) {
                 if (color != "") {
                     objetosSchema[j].setBorderColor(color);
                 } else {
                     objetosSchema[j].unsetBorder();
                 }
             }
         }
     }
 }

/**
 * Ejecuta una descarga del archivo recibido
 * @param {string} fileNameXML 
 * @param {string} fileContentsXML 
 */
function ProcessSaveFile(fileNameXML, fileContentsXML)
{
    const fileName = fileNameXML[0].innerHTML;
    const fileContents = fileContentsXML[0].firstChild.data;

    const encodedUri = encodeURI(fileContents);
    const link = document.createElement("a"); //crea un elemento para poder descargar con el nombre...
    link.setAttribute("href", encodedUri);
    link.setAttribute("download", fileName);
    document.body.appendChild(link);
    link.click(); 
    link.parentNode.removeChild(link);
}

/**
 * Focaliza el schema especificado para obtener un click de él
 * @param {string} schemaXML 
 */
function ProcessGetSchemaClick(schemaXML)
{
    const schemaId = schemaXML[0].getAttribute("id");
    const command = schemaXML[0].getAttribute("command");

    for (let i = 0; i < objetosSchema.length; i++) {
        if (objetosSchema[i].id == schemaId) {
            objetosSchema[i].launchGetClickListener(command);
            break;
        }
    }
}

/**
 * Procesa la configuración de señales, al iniciar la sesión de interfaz remota
 * @param {string} signalConfigurationXML 
 */
function ProcessSignalConfiguration(signalConfigurationXML)
{
    //pillamos las señales X
    const xSignalsXML = signalConfigurationXML.getElementsByTagName('XSignal');
    for (let i = 0; i < xSignalsXML.length; i++) {
        const id = xSignalsXML[i].getAttribute("id");
        const name = xSignalsXML[i].getAttribute("name");
        const units = xSignalsXML[i].getAttribute("units");
        const señalX = new Señal(id, 0, name, units); // 0: X_SIGNAL
        objetosSeñal.push(señalX);
    }
    //pillamos las señales Y
    const ySignalsXML = signalConfigurationXML.getElementsByTagName('YSignal');
    for (let i = 0; i < ySignalsXML.length; i++) {
        const id = ySignalsXML[i].getAttribute("id");
        const name = ySignalsXML[i].getAttribute("name");
        const units = ySignalsXML[i].getAttribute("units");
        const scaleRange = ySignalsXML[i].getAttribute("scale_range");
        const range = ySignalsXML[i].getAttribute("range");
        const nominal = ySignalsXML[i].getAttribute("nominal");
        const symbol = ySignalsXML[i].getAttribute("symbol");
        const señalY = new Señal(id, 1, name, units, scaleRange, range, nominal, symbol); // 1: Y_SIGNAL
        objetosSeñal.push(señalY);
    }
    //pillamos las señales XY
    const xySignalsXML = signalConfigurationXML.getElementsByTagName('XYSignal');
    for (let i = 0; i < xySignalsXML.length; i++) {
        const id = xySignalsXML[i].getAttribute("id");
        const name = xySignalsXML[i].getAttribute("name");
        const units = xySignalsXML[i].getAttribute("units");
        const scaleRange = xySignalsXML[i].getAttribute("scale_range");
        const range = xySignalsXML[i].getAttribute("range");
        const señalXY = new Señal(id, 2, name, units, scaleRange, range); // 2: XY_SIGNAL
        objetosSeñal.push(señalXY);
    }
}

/**
 * Procesa la configuración de tablas interactivas, al iniciar la sesión de interfaz remota
 * @param {string} interactiveTableConfigurationXML 
 */
function ProcessInteractiveTableConfiguration(interactiveTableConfigurationXML) 
{
    const interactiveTablesXML = interactiveTableConfigurationXML.getElementsByTagName("InteractiveTable");
    for (let i = 0; i < interactiveTablesXML.length; i++) {
        const id = interactiveTablesXML[i].getAttribute("id");
        const command = interactiveTablesXML[i].getAttribute("command");
        const interactiveTable = new InteractiveTable(id, command);
        objetosInteractiveTable.push(interactiveTable);
    }
}

/**
 * Procesa la configuración de la interfaz remota.
 * Si se define la distribución de los elementos por la etiqueta HTML,
 * entonces se ignoran las posiciones y tamaños definidos por los propios elementos en el archivo .ric
 * @param {string} configurationXML 
 */
function ProcessConfiguration(configurationXML)
{
    let htmlDefined = false;
    if(configurationXML.getElementsByTagName("HTML").length == 1) {
        htmlDefined = true;
        //primero eliminamos todo lo que no sea #RemoteInterface
        const barraInferior = document.getElementById("barra-inferior");
        barraInferior.parentNode.removeChild(barraInferior);
        //extraemos el html de distribucion de la pagina segun la configuracion .ric del usuario
        const htmlRemoteInterface = configurationXML.getElementsByTagName("HTML")[0].childNodes[1].nodeValue; 
        const remoteInterface = document.getElementById("RemoteInterface");
        remoteInterface.innerHTML = htmlRemoteInterface; //plantamos el html de la distribucion directamente
        ejecutarScripts();//ejecutamos los scripts metidos por innerHTML...
        
    } else {
        //pasamos el xml a una funcion que nos da un html a meter en remoteInterface			
        const remoteInterface = document.getElementById("RemoteInterface");
        remoteInterface.innerHTML = "";
        RemoteInterfaceRicParser(configurationXML, remoteInterface); //plantamos el html de la distribucion directamente
    }
    return htmlDefined;
}

/**
 * Ejecuta los scripts escritos en la definición de HTML del archivo .ric.
 * Para que se ejecuten es preciso que estén marcados con la clase ricScript
 */
function ejecutarScripts()
{
	const scripts = document.getElementsByClassName("ricScript");
	for (let i = 0; i < scripts.length; i++) {
		eval(scripts[i].innerHTML);
	}
}