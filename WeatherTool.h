#ifndef WEATHERTOOL_H
#define WEATHERTOOL_H

#include <QJsonDocument>
#include<QJsonParseError>
#include<QJsonObject>
#include<QJsonValue>
#include<QJsonArray>
#include<map>
#include<QFile>
#include<QCoreApplication>
class WeatherTool
{
public:
    WeatherTool(){
        QString fileName = QCoreApplication::applicationDirPath();
        fileName += "/citycode-2026-1-29.json";
        QFile file(fileName);
        file.open(QIODevice::ReadOnly|QIODevice::Text);
        //文件打开方式：QIODevice::ReadOnly：只读模式 QIODevice::Text：文本模式读取
        QByteArray json = file.readAll();
        file.close();
        QJsonParseError err;
        QJsonDocument jsonDoc = QJsonDocument::fromJson(json, &err);
        QJsonArray citys = jsonDoc.array();
        for(int i = 0; i < citys.size(); i++){
            QString code = citys.at(i).toObject().value("city_code").toString();
            QString city = citys.at(i).toObject().value("city_name").toString();
            if(code.size() > 0){
                m_mapCity2Code.insert(std::pair<QString, QString>(city, code));
            }
        }
    }
    QString operator[](const QString& city){
        std::map<QString, QString>::iterator it = m_mapCity2Code.find(city);
        if(it == m_mapCity2Code.end()){
            it = m_mapCity2Code.find(city + "市");
        }
        if(it == m_mapCity2Code.end()){
            it = m_mapCity2Code.find(city + "县");
        }
        if(it != m_mapCity2Code.end()){
            return it->second;

        }
        return "000000000";
    };
private:
    std::map<QString, QString> m_mapCity2Code;//用于查询
};

#endif // WEATHERTOOL_H
