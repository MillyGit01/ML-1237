/**
 * Descripción: RemoteInterfaceTranslator.js
 * Fecha Creación:27-12-2018		Creado por: Jorge Marina Juárez
 * Fecha Revision:					Revisado por:
 * Modificaciones:
 * Fecha Modificación: 05-07-2019         Modificado por: Miguel Queiruga Portela
 *
 * (c)2018 Desarrollo Soluciones Integrales Plus S.L.
 */

/**
 * Esta clase carga y gestiona las traducciones de los textos de la aplicación.
 */
class RemoteInterfaceTranslator {
	constructor() {
		this.traducciones = {};
		this.currentLang = defaultLang;
		this.ready = false;
	}

	/**
	 * Carga en la variable interna todas las traducciones disponibles.
	 */
	InitTranslator() {
		for (let k = 0; k < translations.length; k++) {
			const lang = translations[k];
			this.traducciones[lang] = {}; //inicializamos la variable dentro del objeto...
			//cargamos el JSON de cada traduccion con AJAX
			loadJSON(
				`/translations/${lang}.json`,
				(data) => {
					this.traducciones[lang] = data; 
					//si ya se ha cargado la ultima traduccion...
					if (k == translations.length - 1) {
						this.ready = true;
					}
				}, //si se carga bien
				() => { console.warn(`The file "${lang}.json" was not loaded.`); } //si no logra cargar
			);
		}
	}

	/**
	 * Devuelve el texto que corresponde a key en el idioma que se ha seleccionado
	 */
	GetText(key) {	
		if(this.traducciones[this.currentLang] == undefined || this.traducciones[this.currentLang][key] == undefined) {
			console.error(`Could not load the "${this.currentLang}" language. The default language was loaded.`);
			return this.traducciones[defaultLang][key];
		}
		return this.traducciones[this.currentLang][key];	
	}
}

/**
 * 
 * @param {string} path - directorio del archivo JSON a cargar
 * @param {function} success - función que se ejecuta si carga el archivo
 * @param {function} error - función que se ejecuta si no carga el archivo
 */
function loadJSON(path, success, error) {
    const xhr = new XMLHttpRequest();
    xhr.onreadystatechange = function()
    {
        if (xhr.readyState === XMLHttpRequest.DONE) {
            if (xhr.status === 200) {
                if (success)
					success(JSON.parse(xhr.responseText));
            } else {
                if (error)
					error(xhr);
            }
        }
    };
    xhr.open("GET", path, true); //false: se carga de manera sincrona
    xhr.send();
}