def by_id(records, record_id):
    for record in records:
        if record['id'] == record_id:
            return record
    raise KeyError(record_id)


def deliver(bot, item, zone):
    if not bot.go_to(item['x'], item['y']):
        return False

    bot.pick()
    if bot.carrying != item['id']:
        return False

    if not bot.go_to(*zone['center']):
        return False

    return bot.drop() == zone['id']
