
#!/usr/bin/env python2
# -*- coding: utf-8 -*-

import sys
import re
import os
import subprocess
import json
import StringIO


environ = {}
environ.update(os.environ)

users = {}


def get_user(email):
    if email in users:
        return users[email]

    payload = {
        "email": email,
        "token": environ["SLACK_SANDWORM_TOKEN"]
    }

    try:
        output = subprocess.check_output(
            ["curl", "-s", "https://slack.com/api/users.lookupByEmail", "-XPUT", '-d' + '&'.join(k+'='+payload[k] for k in payload)])
    except subprocess.CalledProcessError as e:
        raise Exception(email, e)

    try:
        res = json.loads(output)
        if not res["ok"] and 'user' not in res:
            raise Exception(res)
        users[email] = res['user']
        return users[email]
    except Exception as e:
        raise Exception(output, e)


def get_git_history():
    try:
        output = subprocess.check_output(
            ["git", "log", '--pretty=format:{"email":"%ce", "date":"%cd", "subject":"%s", "body":"%b", "commit":"%H"},', environ["CI_COMMIT_BEFORE_SHA"] + '..' + environ['CI_COMMIT_SHA']])
        output = " [" + output.strip("\r\n,\t ") + ']'
        return json.loads(output)
    except subprocess.CalledProcessError as e:
        print(str(e))
        return []


def send_message():
    try:
        user = get_user(email=environ["GITLAB_USER_EMAIL"])
        history = get_git_history()

        payload = {
            "channel": "@{name}".format(**user),
            "unfurl_links": False,
            "attachments": []
        }

        if len(history) > 0:
            assert(str(history[0]['commit']) == str(environ['CI_COMMIT_SHA']))
            is_first_commit = True
            for h in history[:20]:
                user = get_user(h['email'])
                try:
                    attachment = {
                        "color": "#D00000",
                        "fallback": "{subject}".format(**h),
                        "author_name": user["real_name"],
                        # "author_link": "http://flickr.com/bobby/".format(**environ),
                        "author_icon": user["profile"]["image_72"],
                        "title": "{subject}".format(**h),
                        "title_link": environ["CI_PROJECT_URL"] + '/commit/' + h["commit"],
                        "text": "{body}".format(**h)
                    }
                    if is_first_commit:
                        is_first_commit = False
                        attachment.update({
                            "fallback": "Job <{CI_JOB_URL}|{CI_JOB_NAME}> has failed on branch <{CI_PROJECT_URL}/commits/{CI_COMMIT_REF_NAME}|{CI_COMMIT_REF_NAME}>".format(**environ),
                            "pretext": ":no_entry_sign: Job <{CI_JOB_URL}|{CI_JOB_NAME}> has failed on branch <{CI_PROJECT_URL}/commits/{CI_COMMIT_REF_NAME}|{CI_COMMIT_REF_NAME}>\nCommits are the following:".format(**environ),
                        })
                    payload["attachments"].append(attachment)
                except Exception as e:
                    raise Exception(e, user)
        else:  # --amend
            payload["attachments"].append({
                "color": "#D00000",
                "fallback": "Job <{CI_JOB_URL}|{CI_JOB_NAME}> has failed on branch <{CI_PROJECT_URL}/commits/{CI_COMMIT_REF_NAME}|{CI_COMMIT_REF_NAME}>".format(**environ),
                            "pretext": ":no_entry_sign: Job <{CI_JOB_URL}|{CI_JOB_NAME}> has failed on branch <{CI_PROJECT_URL}/commits/{CI_COMMIT_REF_NAME}|{CI_COMMIT_REF_NAME}>\nCommits are the following:".format(**environ),
                            "author_name": user["real_name"],
                            # "author_link": "http://flickr.com/bobby/".format(**environ),
                            "author_icon": user["profile"]["image_72"],
                            "title": "{CI_COMMIT_TITLE}".format(**environ),
                            "title_link": "{CI_PROJECT_URL}/commit/{CI_COMMIT_SHA}".format(**environ),
                            "text": "{CI_COMMIT_DESCRIPTION}".format(**environ)
            })

        formatted_payload = json.dumps(payload)

        print(subprocess.check_output(
            ["curl", "-X", "POST", "--data-urlencode", "payload=" + formatted_payload, environ["SLACK_WEBHOOK"]]))
    except Exception as e:
        print(e)
        # TODO:MP sending mail


if __name__ == '__main__':
    send_message()
