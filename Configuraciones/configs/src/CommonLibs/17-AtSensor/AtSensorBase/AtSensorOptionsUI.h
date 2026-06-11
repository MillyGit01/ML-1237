#ifndef SENSOR_AT_OPTIONS_UI_H
#define SENSOR_AT_OPTIONS_UI_H


#include <QWidget>
#include <QMap>
#include <QVBoxLayout>
#include <QComboBox>
#include <QTextEdit>
#include <QLineEdit>
#include <QPushButton>
#include <QGroupBox>
#include <QLabel>

#include "AtSensorCore.h"
#include <cvb/ui/property_grid.hpp>


class AtSensorOptionsUI : public QWidget
{
		Q_OBJECT
	private:
		AtSensorCore *mSensor = nullptr;
	public:
		AtSensorOptionsUI(AtSensorCore* sensor, QWidget* parent) : QWidget(parent), mSensor(sensor)
		{
			setupUI();
		}

	private slots:
		void setupUI()
		{
			try
			{
				// Qt Window and layout
				auto layout = new QVBoxLayout;
				if(!mSensor->mDevice)
					return;

				std::map<Cvb::String, Cvb::NodeMapPtr> nodemaps;
				nodemaps = mSensor->mDevice->NodeMaps();
				auto cbNodeMaps = new QComboBox;
				for (std::map<Cvb::String, Cvb::NodeMapPtr>::iterator it = nodemaps.begin(); it != nodemaps.end(); ++it)
					cbNodeMaps->addItem(Cvb::UI::CvbToQt(it->first));
				layout->addWidget(cbNodeMaps);

				// Visibility selection
				auto cbVisibility = new QComboBox;
				cbVisibility->addItem("Beginner");
				cbVisibility->addItem("Expert");
				cbVisibility->addItem("Guru");
				layout->addWidget(cbVisibility);

				// Show the camera node map / property grid
				auto grid = new Cvb::UI::PropertyGrid(mSensor->mDevice->NodeMap(CVB_LIT("Device")));
				grid->SetVisibility(Cvb::Visibility::Beginner);
				layout->addWidget(grid);

				// Property information
				auto propertyInfo = new QTextEdit;
				propertyInfo->setReadOnly(true);
				layout->addWidget(propertyInfo);

				// Set search result color
				grid->SetSearchResultBackgroundColor(QColor(255, 255, 150));

				// Provide a search for a specific property
				auto searchLayout = new QHBoxLayout;
				searchLayout->addWidget(new QLabel(tr("Search:")));
				auto search = new QLineEdit;
				search->setPlaceholderText(tr("Search property..."));
				searchLayout->addWidget(search);
				layout->addLayout(searchLayout);

				// Nodemap selection
				QObject::connect(cbNodeMaps, QOverload<int>::of(&QComboBox::currentIndexChanged), [=](int /*index*/)
				{
					// Set the selected nodemap
					grid->SetNodeMap(nodemaps.at(Cvb::UI::QtToCvb(cbNodeMaps->currentText())));
					// Reset the search text
					search->setText("");
					grid->ResetSearch();
				});

				// Visibility selection
				QObject::connect(cbVisibility, QOverload<int>::of(&QComboBox::currentIndexChanged), [=](int index)
				{
					// Set the selected visibility
					switch (index)
					{
						case 0: grid->SetVisibility(Cvb::Visibility::Beginner); break;
						case 1: grid->SetVisibility(Cvb::Visibility::Expert); break;
						case 2: grid->SetVisibility(Cvb::Visibility::Guru); break;
					}
				});

				// Property selection provides info on the property in the propertyInfo field
				QObject::connect(grid, &Cvb::UI::PropertyGrid::clicked, [=](const QModelIndex & index)
				{
					propertyInfo->setText(grid->HtmlFormattedDescription(index));
				});

				// Start the search for a property
				QObject::connect(search, &QLineEdit::returnPressed, [=]()
				{
					if (search->text().isEmpty())
					{
						grid->ResetSearch();
						return;
					}
					auto found = grid->Search(search->text());
					grid->ExpandSearchResult(found);
				});

				this->setLayout(layout);
				this->setAttribute(Qt::WA_DeleteOnClose);

				grid->StartAutoUpdate(500);

			}
			catch (const std::exception& error)
			{
				std::cout << error.what() << std::endl;
				return;
			}
		}

};

#endif // SENSORATOPTIONSUI_H
